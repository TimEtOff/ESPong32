#include "Network.h"

void Network::disable()
{
    this->state = OFF;
    menu.reset();
}

void Network::backToMenu()
{
    if (this->state = MASTER_PAIRING)
        SerialBT.discoverAsyncStop();
    if (!SerialBT.isClosed())
        SerialBT.end();
    Serial.println("Back to menu");
    pairingMenu.reset();
    masterChoosingMenu.reset();
    slaveWaitingMenu.reset();
    this->state = MAIN_MENU;
}

void Network::hostGame()
{
    this->state = MASTER_PAIRING;
    role = ESP_SPP_ROLE_MASTER;
    SerialBT.begin(MASTERBT_NAME, true);
    Serial.println("Starting master discoverAsync...");
    if (SerialBT.discoverAsync([](BTAdvertisedDevice *pDevice) {
        //BTAdvertisedDeviceSet*set = reinterpret_cast<BTAdvertisedDeviceSet*>(pDevice);
        //btDeviceList[pDevice->getAddress()] = * set;
        Serial.printf(">>>>>>>>>>>Found a new device asynchronously: %s\n", pDevice->toString().c_str());
    })) {} else {
        Serial.println("Error on discoverAsync f.e. not working after a \"connect\"");
    }
    menu.reset();
}

void Network::joinGame()
{
    this->state = SLAVE_PAIRING;
    role = ESP_SPP_ROLE_SLAVE;
    SerialBT.begin(SLAVEBT_NAME);
    Serial.println("Started slave bluetooth");
    menu.reset();
}

void Network::foundSlave()
{
    this->state = MASTER_MENU;
    Serial.println("Connected to a slave");
    SerialBT.discoverAsyncStop();
    pairingMenu.reset();
    masterChoosingMenu.reset();
}

void Network::startEndlessGameMaster()
{
    this->state = MASTER_PLAYING;
    partie = new JeuNetwork(display, true, true);
    masterChoosingMenu.reset();
    
    JsonDocument doc;

    doc["endless"] = true;
    String txt;
    serializeJson(doc, txt);
    SerialBT.println(txt);
    Serial.printf("Start endless: %s\n", txt.c_str());
}

void Network::startDuelGameMaster()
{
    this->state = MASTER_PLAYING;
    partie = new JeuNetwork(display, true, false);
    masterChoosingMenu.reset();

    JsonDocument doc;
    doc["endless"] = false;
    String txt;
    serializeJson(doc, txt);
    SerialBT.println(txt);
    Serial.printf("Start duel: %s\n", txt);
}

void Network::startGameSlave(bool time)
{
    this->state = SLAVE_PLAYING;
    partie = new JeuNetwork(display, false, time);
    slaveWaitingMenu.reset();
}

void Network::foundMaster()
{
    this->state = SLAVE_WAITING;
    Serial.println("Connected to a master");
    pairingMenu.reset();
    slaveWaitingMenu.reset();
}

void Network::findDevices()
{
    BTScanResults *btDeviceList = SerialBT.getScanResults();  // maybe accessing from different threads!
    if (btDeviceList->getCount() > 0) {
        BTAddress addr;
        int channel = 0;
        Serial.println("Found devices:");
        for (int i = 0; i < btDeviceList->getCount(); i++) {
            BTAdvertisedDevice *device = btDeviceList->getDevice(i);
            Serial.printf(" ----- %s  %s %d\n", device->getAddress().toString().c_str(), device->getName().c_str(), device->getRSSI());
            if (String(device->getName().c_str()) == SLAVEBT_NAME) {
                std::map<int, std::string> channels = SerialBT.getChannels(device->getAddress());
                Serial.printf("scanned for services, found %lu\n", (unsigned long)channels.size());
                for (auto const &entry : channels) {
                    Serial.printf("     channel %d (%s)\n", entry.first, entry.second.c_str());
                }
                if (channels.size() > 0) {
                    addr = device->getAddress();
                    channel = channels.begin()->first;
                }
            }
        }
        if (addr) {
            Serial.printf("connecting to %s - %d\n", addr.toString().c_str(), channel);
            SerialBT.connect(addr, channel, sec_mask, role);
            foundSlave();
        }
    }
}

void Network::waitAnim(String *str)
{
    for (int i = 0; i < waiting/10; i++)
        *str += ".";
    waiting++;
    if (waiting >= 40)
        waiting = 0;
    delay(1);
}

Network::Network(Adafruit_SH110X &display) : display(display), menu(display, String("Jouer r\x82seau")),
    pairingMenu(display, "Connexion"), masterChoosingMenu(display, "Choix du mode"), slaveWaitingMenu(display, "En attente")
{
    menu.addOption("H\x82""berger", &Network::hostGame, this);
    menu.addOption("Rejoindre", &Network::joinGame, this);
    menu.addOption("Retour", &Network::disable, this);

    pairingMenu.addOption(pairingText);
    pairingMenu.addOption("Retour", &Network::backToMenu, this);

    masterChoosingMenu.addOption(endlessText, &Network::startEndlessGameMaster, this);
    masterChoosingMenu.addOption(duelText, &Network::startDuelGameMaster, this);
    masterChoosingMenu.addOption("Retour", &Network::backToMenu, this);

    slaveWaitingMenu.addOption(waitingHostText);
    slaveWaitingMenu.addOption("Retour", &Network::backToMenu, this);
}

void Network::networkLoop()
{
    switch (state) {
        case MAIN_MENU:
            menu.show();
            break;
        case MASTER_PAIRING:
            *pairingText = "Recherche";
            waitAnim(pairingText);
            pairingMenu.show();
            findDevices();
            break;
        case SLAVE_PAIRING:
            *pairingText = "Recherche";
            waitAnim(pairingText);
            pairingMenu.show();
            if (SerialBT.connected())
                foundMaster();
            break;
        case MASTER_MENU:
            masterChoosingMenu.show();
            if (!SerialBT.connected())
                backToMenu(); // TODO Display best time infini + delete pointer partie
            break;
        case SLAVE_WAITING:
            *waitingHostText = "Choix";
            waitAnim(waitingHostText);
            slaveWaitingMenu.show();
            if (!SerialBT.connected())
                backToMenu();
            if (SerialBT.available()) {
                JsonDocument doc;
                String txt;
                txt = SerialBT.readStringUntil('\n');
                Serial.println(txt);
                DeserializationError error = deserializeJson(doc, txt);
                bool endless = doc["endless"];
                if (partie != nullptr)
                    delete partie;
                partie = new JeuNetwork(display, false, endless);
                this->state = SLAVE_PLAYING;
            }
            break;

        case MASTER_PLAYING:
            partie->show();
            // Loads p2 pos
            if (SerialBT.available()) {
                JsonDocument doc;
                String txt;
                txt = SerialBT.readStringUntil('\n');
                DeserializationError error = deserializeJson(doc, txt);
                partie->loadP2(doc["p2"].as<JsonArray>());
            }
            partie->move();
            // Sends positions
            {
                String json;
                JsonDocument doc;
                partie->getJson(doc);
                serializeJson(doc, json);
                SerialBT.println(json);
            }

            partie->calculeballeperdu();
            if (partie->isEndless()) {
                if (partie->getballeperdu() > 0 || partie->getballeperdup2() > 0) {
                    this->state = MASTER_MENU;
                    if (timerCounter > bestTimeMulti)
                        bestTimeMulti = timerCounter;

                    JsonDocument doc;
                    doc["end"] = true;
                    doc["time"] = timerCounter;
                    String txt;
                    serializeJson(doc, txt);
                    SerialBT.println(txt);

                    *endlessText = "Infini (" + String(bestTimeMulti / 60) + ":" + String(bestTimeMulti % 60) + ")";
                    partie->reset();
                }
            } else {
                if (partie->getballeperdu() >= 10 || partie->getballeperdup2() >= 10) {
                    this->state = MASTER_MENU;

                    JsonDocument doc;
                    doc["end"] = true;
                    JsonArray scoreArr = doc["score"].to<JsonArray>();
                    scoreArr.add(partie->getballeperdu());
                    scoreArr.add(partie->getballeperdup2());
                    String txt;
                    serializeJson(doc, txt);
                    SerialBT.println(txt);
                    
                    *duelText = "Duel (" + String(scoreArr[1].as<int>()) + " - " + String(scoreArr[0].as<int>()) + ")";
                    partie->reset();
                }
            }

            if (!SerialBT.connected())
                backToMenu();
            
            delay(1);
            break;
        case SLAVE_PLAYING:
            partie->show();
            partie->move();
            // Sends p2
            {
                String json;
                JsonDocument doc;
                partie->getJson(doc);
                serializeJson(doc, json);
                SerialBT.println(json);
            }
            
            if (SerialBT.available()) {
                JsonDocument doc;
                String txt;
                txt = SerialBT.readStringUntil('\n');
                DeserializationError error = deserializeJson(doc, txt);

                if (doc["end"].as<bool>()) {
                    this->state = SLAVE_WAITING;
                    if (partie->isEndless()) {
                        if (doc["time"].as<int>() > bestTimeMulti)
                            bestTimeMulti = timerCounter;
                        *endlessText = "Infini (" + String(bestTimeMulti / 60) + ":" + String(bestTimeMulti % 60) + ")";
                    } else {
                        JsonArray score = doc["score"].as<JsonArray>();
                        *duelText = "Duel (" + String(score[1].as<int>()) + " - " + String(score[0].as<int>()) + ")";
                    }
                    partie->reset();
                } else {
                    partie->loadPositions(doc);
                }
            }

            if (!SerialBT.connected())
                backToMenu();
            break;
        default:
            disable();
    }
}

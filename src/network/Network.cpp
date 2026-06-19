#include "network/Network.h"

void Network::disable()
{
    this->state = OFF;
    menu.reset();
}

void Network::backToMenu()
{
    SerialBT.discoverAsyncStop();
    
    if (SerialBT.connected()) {
        SerialBT.disconnect();
        delay(100);
    }

    pairingMenu.reset();
    masterChoosingMenu.reset();
    slaveWaitingMenu.reset();
    if (partie != nullptr) {
        delete partie;
        partie = nullptr;
    }
    this->state = MAIN_MENU;
}

void Network::hostGame()
{
    this->state = MASTER_PAIRING;
    role = ESP_SPP_ROLE_MASTER;
    SerialBT.begin(MASTERBT_NAME, true);
    delay(500);
    
    SerialBT.discoverClear();
    Serial.println("Starting master discoverAsync...");
    if (SerialBT.discoverAsync([](BTAdvertisedDevice *pDevice) {
        //BTAdvertisedDeviceSet*set = reinterpret_cast<BTAdvertisedDeviceSet*>(pDevice);
        //btDeviceList[pDevice->getAddress()] = * set;
        Serial.printf(">>>>>>>>>>>Found a new device asynchronously: %s\n", pDevice->toString().c_str());
    })) {
        Serial.println("Discovery started");
    } else {
        // FIXME Hosting always fails if it already hosted once and disconnected. Can only host again after reset
        Serial.println("Error on discoverAsync f.e. not working after a \"connect\"");
    }
    menu.reset();
}

void Network::joinGame()
{
    this->state = SLAVE_PAIRING;
    role = ESP_SPP_ROLE_SLAVE;
    SerialBT.begin(SLAVEBT_NAME);
    delay(500);  // Wait for Bluetooth to initialize properly
    Serial.println("Started slave bluetooth");
    menu.reset();
}

void Network::funFct()
{
    this->backToMenu();
    fun = true;
    Serial.println("FUN ! FUN ! FUN !");
    Serial.println("   CHAOS ! CHAOS !");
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
    if (partie != nullptr) {
        delete partie;
        partie = nullptr;
    }
    partie = new GameNetwork(display, true, true);
    timerCounter = 0;
    countTime = true;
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
    if (partie != nullptr) {
        delete partie;
        partie = nullptr;
    }
    partie = new GameNetwork(display, true, false);
    timerCounter = 0;
    countTime = true;
    masterChoosingMenu.reset();

    JsonDocument doc;
    doc["endless"] = false;
    String txt;
    serializeJson(doc, txt);
    SerialBT.println(txt);
    Serial.printf("Start duel: %s\n", txt.c_str());
}

void Network::startGameSlave(bool time)
{
    this->state = SLAVE_PLAYING;
    if (partie != nullptr) {
        delete partie;
        partie = nullptr;
    }
    partie = new GameNetwork(display, false, time);
    countTime = false;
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
            SerialBT.discoverAsyncStop();
            SerialBT.discoverClear();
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
    pairingMenu.addOption("");
    pairingMenu.addOption("", &Network::funFct, this);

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
            if (!fun)
                menu.show();
            else {
                display.clearDisplay();
                if (waiting < 5)
                    display.drawXBitmap(0, 0, JevilF3_bits, JevilF3_width, JevilF3_height, SH110X_WHITE);
                else if (waiting < 10)
                    display.drawXBitmap(0, 0, JevilF2_bits, JevilF2_width, JevilF2_height, SH110X_WHITE);
                else
                    display.drawXBitmap(0, 0, JevilF1_bits, JevilF1_width, JevilF1_height, SH110X_WHITE);

                waiting++;
                if (waiting > 15)
                    waiting = 0;
                display.display();
                delay(1);
            }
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
                backToMenu();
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
                if (partie != nullptr) {
                    delete partie;
                    partie = nullptr;
                }
                partie = new GameNetwork(display, false, endless);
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

            partie->calculateLostBall();
            if (partie->isEndless()) {
                if (partie->getLostBallCount() > 0 || partie->getLostBallCountP2() > 0) {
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
                if (partie->getLostBallCount() >= 10 || partie->getLostBallCountP2() >= 10) {
                    this->state = MASTER_MENU;

                    JsonDocument doc;
                    doc["end"] = true;
                    JsonArray scoreArr = doc["score"].to<JsonArray>();
                    scoreArr.add(partie->getLostBallCount());
                    scoreArr.add(partie->getLostBallCountP2());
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

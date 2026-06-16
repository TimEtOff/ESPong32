#ifndef NETWORK_H
#define NETWORK_H

#include <Arduino.h>
#include <WString.h>
#include <BluetoothSerial.h>

#include "interface/Menu.h"
#include "network/GameNetwork.h"
#include "interface/Fun.h"

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif

#if !defined(CONFIG_BT_SPP_ENABLED)
#error Serial Bluetooth not available or not enabled. It is only available for the ESP32 chip.
#endif

#define MASTERBT_NAME String("ESPong32-Master")
#define SLAVEBT_NAME String("ESPong32-Slave")

enum NetworkState {
    OFF,
    MAIN_MENU,
    MASTER_PAIRING,
    MASTER_MENU,
    MASTER_PLAYING,
    SLAVE_PAIRING,
    SLAVE_WAITING,
    SLAVE_PLAYING
};

class Network {
private:
    Adafruit_SH110X &display;
    BluetoothSerial SerialBT;
    Menu menu;
    Menu pairingMenu;
    Menu masterChoosingMenu;
    Menu slaveWaitingMenu;

    GameNetwork *partie;
    int bestTimeMulti;

    int waiting = 0;
    bool fun = false;
    String *pairingText = new String("Recherche");
    String *waitingHostText = new String("L'h\x82""bergeur choisit");
    String *endlessText = new String("Infini");
    String *duelText = new String("Duel");

    esp_spp_sec_t sec_mask = ESP_SPP_SEC_NONE;  // or ESP_SPP_SEC_ENCRYPT|ESP_SPP_SEC_AUTHENTICATE to request pincode confirmation
    esp_spp_role_t role = ESP_SPP_ROLE_SLAVE;   // or ESP_SPP_ROLE_MASTER

    void disable();
    void backToMenu();
    void hostGame();
    void joinGame();
    void funFct();
    void foundMaster();
    void foundSlave();
    void startEndlessGameMaster();
    void startDuelGameMaster();
    void startGameSlave(bool time);

    void findDevices();
    void waitAnim(String *str);

public:
    Network(Adafruit_SH110X &display);
    
    enum NetworkState state = OFF;

    void networkLoop();
};

#endif

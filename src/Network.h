#ifndef NETWORK_H
#define NETWORK_H

#include <Arduino.h>
#include <WString.h>

#include "Menu.h"

enum NetworkState {
    OFF,
    MAIN_MENU,
    OWNER_PAIRING,
    OWNER_PLAYING,
    SLAVE_PAIRING,
    SLAVE_PLAYING
};

class Network {
private:
    Adafruit_SH110X &display;
    Menu menu;

    void disable();
    void hostGame();
    void joinGame();

public:
    Network(Adafruit_SH110X &display);
    
    enum NetworkState state = OFF;

    void networkLoop();
};

#endif

#include "Network.h"

void Network::disable()
{
    this->state = OFF;
}

void Network::hostGame()
{
    this->state = OWNER_PAIRING;
}

void Network::joinGame()
{
    this->state = SLAVE_PAIRING;
}

Network::Network(Adafruit_SH110X &display) : display(display), menu(display, String("Jouer r\x82seau"))
{
    menu.addOption("H\x82""berger", &Network::hostGame, this);
    menu.addOption("Rejoindre", &Network::joinGame, this);
    menu.addOption("Retour", &Network::disable, this);
}

void Network::networkLoop()
{
    if (state == MAIN_MENU) {
        menu.show();
    } else {
        disable(); // Temp
    }
}

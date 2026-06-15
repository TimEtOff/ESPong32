#include "Joystick.h"
#include "jeu.h"

Jeu::Jeu(Adafruit_SH110X &display) : display(display), bale(display){
    x1 = 5;
    y1 = 2;
    h = 18;
    w = 4;
}

Jeu::Jeu(Jeu &j) : display(j.display), bale(display) {}

Jeu::~Jeu(){
}

void Jeu::move() {
    //mouvement du joueur
    if(readJoystick(Y_AXIS) == UP && y1 > 0){
        y1 -= 2;
    }
    if(readJoystick(Y_AXIS) == DOWN && y1 < display.height()-18){
        y1 += 2;
    }

    //mouvement de la balle
    //bale.moveball();
}

void Jeu::show()
{
    display.clearDisplay();
    display.fillRect(x1, y1, w, h, SH110X_WHITE);
    bale.showball();
    display.display();
}
#include "Joystick.h"
#include "jeu.h"

Jeu::Jeu(Adafruit_SH110X &display) : display(display) {
    x1 = 5;
    y1 = 2;
    h = 18;
    w = 4;
}

Jeu::Jeu(Jeu &j) : display(j.display) {}

void Jeu::move() {
    if(readJoystick(Y_AXIS) == UP && y1 > 0){
        y1 -= 2;
    }
    if(readJoystick(Y_AXIS) == DOWN && y1 < display.height()-18){
        y1 += 2;
    }
}

void Jeu::show()
{
    display.clearDisplay();
    display.fillRect(x1, y1, w, h, SH110X_WHITE);
    display.display();
}
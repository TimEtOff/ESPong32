#ifndef JEU_H
#define JEU_H

#include <Adafruit_SH110X.h>

#include "Joystick.h"

using namespace std;

class Jeu
{
private:
    Adafruit_SH110X &display;
    int16_t x1, y1, w, h;
public:
    Jeu(Adafruit_SH110X &display);
    Jeu(Jeu &j);
    void move();
    void show();
};

#endif
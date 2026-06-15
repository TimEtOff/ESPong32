#ifndef JEU_H
#define JEU_H

#include <Adafruit_SH110X.h>

#include "Joystick.h"
#include "ball.h"

using namespace std;

class Jeu
{
private:
    Adafruit_SH110X &display;
    int16_t x1, y1, w, h;
    Ball bale;
    int balleperdu;
public:
    Jeu(Adafruit_SH110X &display);
    Jeu(Jeu &j);
    ~Jeu();
    void move();
    void show();
    int getballeperdu();
    void calculeballeperdu();
};

#endif
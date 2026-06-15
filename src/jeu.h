#ifndef JEU_H
#define JEU_H

#include <Adafruit_SH110X.h>

#include "Joystick.h"
#include "ball.h"
#include "Paddle.h"

using namespace std;

class Jeu
{
private:
    Adafruit_SH110X &display;
    Paddle p1;
    Hitbox upBorder, downBorder, rightBorder;
    Ball ball;
    int balleperdu;
    bool openField;
public:
    Jeu(Adafruit_SH110X &display, bool openField = false, bool exchanged = false);
    void move();
    void show();
    int getballeperdu();
    void calculeballeperdu();
};

#endif
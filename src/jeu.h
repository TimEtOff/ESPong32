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
    Ball ball;
    int balleperdu;
public:
    Jeu(Adafruit_SH110X &display, bool openField = false);
    Jeu(Jeu &j);
    ~Jeu();
    void move();
    void show();
    int getballeperdu();
    void calculeballeperdu();
};

#endif
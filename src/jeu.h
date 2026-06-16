#ifndef JEU_H
#define JEU_H

#include <Adafruit_SH110X.h>
#include <rom/ets_sys.h>

#include "Joystick.h"
#include "ball.h"
#include "Paddle.h"

using namespace std;

class Jeu
{
protected:
    Adafruit_SH110X &display;
    Paddle p1;
    Hitbox upBorder, downBorder, rightBorder;
    Ball ball;
    int augmentevitesse;
    int balleperdu;
    bool openField;

    hw_timer_t *timer = NULL;
public:
    Jeu(Adafruit_SH110X &display, bool openField = false, bool exchanged = false);

    void stopTimer();
    virtual void reset();
    void move();
    void show(bool time = false);
    int getballeperdu();
    virtual void calculeballeperdu(bool time = false);
};

extern int timerCounter;
void IRAM_ATTR timerIsr();

#endif
#ifndef JEU_H
#define JEU_H

#include <Adafruit_SH110X.h>
#include <rom/ets_sys.h>

#include "interface/Joystick.h"
#include "game/Ball.h"
#include "game/Paddle.h"

using namespace std;

class Game
{
protected:
    Adafruit_SH110X &display;
    Paddle p1;
    Hitbox upBorder, downBorder, rightBorder;
    Ball ball;
    int increaseSpeed;
    int lostBallCount;
    bool openField;

    hw_timer_t *timer = NULL;
public:
    Game(Adafruit_SH110X &display, bool openField = false, bool exchanged = false);

    void stopTimer();
    virtual void reset();
    void move();
    void show(bool time = false);
    int getLostBallCount();
    virtual void calculateLostBall(bool time = false);
};

extern int timerCounter;
void IRAM_ATTR timerIsr();

#endif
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
    int lostBallCount = 0;
    bool openField;

public:
    Game(Adafruit_SH110X &display, bool openField = false, bool exchanged = false);

    virtual void reset();
    void move();
    void show(bool time = false);
    int getLostBallCount();
    virtual void calculateLostBall(bool time = false);
};

extern unsigned long long timerCounter;
extern bool countTime;

#endif
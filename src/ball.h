#ifndef BALL_H
#define BALL_H

#include <cmath>
#include <vector>
#include <Adafruit_SH110X.h>

#include "Paddle.h"

using namespace std;

class Ball
{
private:
    int r, direction;
    double x, y, speed;
    bool openField;
    bool touchBorder = false;
    Adafruit_SH110X &display;
    vector<Paddle *> paddles;
public:
    Ball(Adafruit_SH110X &display, bool openField);
    Ball(Ball &b);
    int getx();
    int gety();
    int getr();
    int getDirection();
    void changeDirection();
    void setDirection(int dir);
    void addPaddle(Paddle *p);

    void move();
    void show();
    void reset();
};


#endif
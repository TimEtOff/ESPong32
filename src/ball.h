#ifndef BALL_H
#define BALL_H

#include <Adafruit_SH110X.h>

class Ball
{
private:
    int x, y, r;
    Adafruit_SH110X &display;
public:
    Ball(Adafruit_SH110X &display);
    Ball(Ball &b);
    int getx();
    int gety();
    int getr();
    void showball();
    void moveball();
    void ballreset();
};


#endif
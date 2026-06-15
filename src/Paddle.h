#ifndef PADDLE_H
#define PADDLE_H

#include <Adafruit_SH110X.h>

#include "Joystick.h"

#define MAXBOUNCEANGLE 75

class Paddle
{
private:
    Adafruit_SH110X &display;
public:
    int x, y, w, h;

    Paddle(Adafruit_SH110X &display, int x, int y, int w = 4, int h = 18);

    void move();
    void show();
    int inBounds(int bx, int by, int br);
};

#endif
#ifndef PADDLE_H
#define PADDLE_H

#include <Adafruit_SH110X.h>

#include "Joystick.h"
#include "Hitbox.h"

#define MAXBOUNCEANGLE 75

class Paddle: public Hitbox
{
private:
    Adafruit_SH110X &display;
    bool left;
public:
    Paddle(Adafruit_SH110X &display, int x, int y, int w = 4, int h = 18, bool left = true);

    void move();
    void show();
    virtual void collide(Ball *b);
};

#endif
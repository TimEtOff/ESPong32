#ifndef PADDLE_H
#define PADDLE_H

#include <Adafruit_SH110X.h>
#include <ArduinoJson.h>

#include "Joystick.h"
#include "Hitbox.h"

#define MAXBOUNCEANGLE 75

class Paddle: public Hitbox
{
private:
    Adafruit_SH110X &display;
public:
    Paddle(Adafruit_SH110X &display, int x, int y, int w = 4, int h = 18);
    void move();
    void show(int xoffset = 0);
    virtual void collide(Ball *b);

    JsonArray getJson() const;
};

#endif
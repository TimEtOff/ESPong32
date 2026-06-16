#ifndef BALL_H
#define BALL_H

#include <cmath>
#include <vector>
#include <Adafruit_SH110X.h>
#include <ArduinoJson.h>

#include "game/Hitbox.h"

using namespace std;

class Hitbox; // Forward declaration or error

class Ball
{
private:
    int r, direction;
    double x, y, speed;
    Adafruit_SH110X &display;
    vector<Hitbox *> hitboxes;
public:
    Ball(Adafruit_SH110X &display);
    Ball(Ball &b);

    double getX() const;
    void setX(double nx);

    double getY() const;
    void setY(double ny);

    int getR() const;
    void setR(int nr);

    int getDirection() const;
    void changeDirection();
    void setDirection(int dir);

    double getSpeed();
    void setSpeed(double nspeed);

    void addHitbox(Hitbox *h);
    void calculateMovement(double *x, double *y);

    void move();
    void show(int xoffset = 0);
    void reset();

    void getJson(JsonArray &pos) const;
};


#endif
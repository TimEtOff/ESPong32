#ifndef HITBOX_H
#define HITBOX_H

#include <set>
#include <map>
#include <cmath>
#include <Adafruit_SH110X.h>
#include <ArduinoJson.h>

#include "game/Ball.h"

using namespace std;

enum Touching {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

class Ball; // Forward declaration or error

class Hitbox
{
protected:
    set<Ball *> touching;
    std::map<Ball *, Touching> touchDirection;

    bool collisionCheck(Ball *b, int nX, int nY);
    void remove(Ball *b);
public:
    int x, y, w, h;

    Hitbox(int x, int y, int w, int h);

    void show(Adafruit_SH110X &display, int xoffset = 0, bool fill = true);
    virtual bool collision(Ball *b);
    virtual void collide(Ball *b); // Updates the ball values (pointers) if there is a collision

    void getJson(JsonArray &pos) const;
};

#endif


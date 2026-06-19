#ifndef JEUNETWORK_H
#define JEUNETWORK_H

#include <Arduino.h>

#include "game/Game.h"

class GameNetwork: public Game
{
private:
    Paddle p2;
    int lostBallCountP2 = 0;
    bool host;
    bool time;
public:
    GameNetwork(Adafruit_SH110X &display, bool host, bool time = false);

    void loadP2(const JsonArray &json);
    void show();
    void move();
    virtual void reset();
    virtual void calculateLostBall();
    int getLostBallCountP2() const;
    bool isEndless() const;

    void getJson(JsonDocument &doc) const;
    void loadPositions(JsonDocument &doc);
};

#endif
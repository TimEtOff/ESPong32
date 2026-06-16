#ifndef JEUNETWORK_H
#define JEUNETWORK_H

#include <Arduino.h>

#include "jeu.h"

class JeuNetwork: public Jeu
{
private:
    Paddle p2;
    int balleperduep2;
    bool host;
    bool time;
public:
    JeuNetwork(Adafruit_SH110X &display, bool host, bool time = false);

    void loadP2(const JsonArray &json);
    void show();
    void move();
    virtual void reset();
    virtual void calculeballeperdu();
    int getballeperdup2() const;
    bool isEndless() const;

    void getJson(JsonDocument &doc) const;
    void loadPositions(JsonDocument &doc);
};

#endif
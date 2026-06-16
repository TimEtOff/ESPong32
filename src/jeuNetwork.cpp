#include "jeuNetwork.h"

JeuNetwork::JeuNetwork(Adafruit_SH110X &display, bool host, bool time):
    Jeu(display, true), p2(display, display.width() * 2 - 5 - 4, display.height()/2 - 9),
    host(host),
    time(time)
{
    ball.addHitbox(&p2);
}

void JeuNetwork::loadP2(const JsonArray &json)
{
    p2.x = json[0];
    p2.y = json[1];
    p2.w = json[2];
    p2.h = json[3];
}

void JeuNetwork::show()
{
    if (host) {
        p2.show();
        Jeu::show(time);
        if (!time) {
            display.setCursor(10, 5);
            display.printf("%d:%d", balleperduep2, balleperdu);
        }
        display.display();
    } else {
        display.clearDisplay();
        p1.show(display.width());
        p2.show(display.width());
        ball.show(display.width());
        if (time) {
            display.setCursor(10, 5);
            display.printf("%d:%d", timerCounter/60, timerCounter % 60);
        } else {
            display.setCursor(10, 5);
            display.printf("%d:%d", balleperduep2, balleperdu);
        }
        display.display();
    }
}

void JeuNetwork::move()
{
    if (host)
        Jeu::move();
    else
        p2.move();
}

void JeuNetwork::reset()
{
    Jeu::reset();
    balleperduep2 = 0;
}

void JeuNetwork::calculeballeperdu()
{
    Jeu::calculeballeperdu(time);
    if(ball.getx() >= display.width() * 2 + ball.getr()){
        balleperduep2 ++;
        ball.reset();
        if(!time){
            timerCounter = 0;
        }
    }
}

int JeuNetwork::getballeperdup2() const
{
    return balleperduep2;
}

bool JeuNetwork::isEndless() const
{
    return time;
}

void JeuNetwork::getJson(JsonDocument &doc) const
{
    if (host) {
        doc["end"] = false;

        doc["timer"] = timerCounter;
        JsonArray scoreArr = doc["score"].to<JsonArray>();
        scoreArr.add(balleperdu);
        scoreArr.add(balleperduep2);

        JsonArray ballArr = doc["ball"].to<JsonArray>();
        ball.getJson(ballArr);

        JsonArray p1Arr = doc["p1"].to<JsonArray>();
        p1.getJson(p1Arr);
    } else {
        JsonArray p2Arr = doc["p2"].to<JsonArray>();
        p2.getJson(p2Arr);
    }
}

void JeuNetwork::loadPositions(JsonDocument &doc)
{
    timerCounter = doc["timer"].as<int>();
    JsonArray scoreArr = doc["score"].as<JsonArray>();
    balleperdu = scoreArr[0];
    balleperduep2 = scoreArr[1];

    JsonArray ballData = doc["ball"].as<JsonArray>();
    ball.setx(ballData[0].as<double>());
    ball.sety(ballData[1].as<double>());
    ball.setr(ballData[2].as<int>());

    JsonArray p1Data = doc["p1"].as<JsonArray>();
    p1.x = p1Data[0].as<double>();
    p1.y = p1Data[1].as<double>();
    p1.w = p1Data[2].as<int>();
    p1.h = p1Data[3].as<int>();
}

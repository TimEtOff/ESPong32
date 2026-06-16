#include "network/GameNetwork.h"

GameNetwork::GameNetwork(Adafruit_SH110X &display, bool host, bool time):
    Game(display, true), p2(display, display.width() * 2 - 5 - 4, display.height()/2 - 9),
    host(host),
    time(time)
{
    ball.addHitbox(&p2);
}

void GameNetwork::loadP2(const JsonArray &json)
{
    p2.x = json[0];
    p2.y = json[1];
    p2.w = json[2];
    p2.h = json[3];
}

void GameNetwork::show()
{
    if (host) {
        p2.show();
        Game::show(time);
        if (!time) {
            display.setCursor(10, 5);
            display.printf("%d:%d", lostBallCountP2, lostBallCount);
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
            display.printf("%d:%d", lostBallCountP2, lostBallCount);
        }
        display.display();
    }
}

void GameNetwork::move()
{
    if (host)
        Game::move();
    else
        p2.move();
}

void GameNetwork::reset()
{
    Game::reset();
    lostBallCountP2 = 0;
}

void GameNetwork::calculateLostBall()
{
    Game::calculateLostBall(time);
    if(ball.getX() >= display.width() * 2 + ball.getR()){
        lostBallCountP2 ++;
        ball.reset();
        if(!time){
            timerCounter = 0;
        }
    }
}

int GameNetwork::getLostBallCountP2() const
{
    return lostBallCountP2;
}

bool GameNetwork::isEndless() const
{
    return time;
}

void GameNetwork::getJson(JsonDocument &doc) const
{
    if (host) {
        doc["end"] = false;

        doc["timer"] = timerCounter;
        JsonArray scoreArr = doc["score"].to<JsonArray>();
        scoreArr.add(lostBallCount);
        scoreArr.add(lostBallCountP2);

        JsonArray ballArr = doc["ball"].to<JsonArray>();
        ball.getJson(ballArr);

        JsonArray p1Arr = doc["p1"].to<JsonArray>();
        p1.getJson(p1Arr);
    } else {
        JsonArray p2Arr = doc["p2"].to<JsonArray>();
        p2.getJson(p2Arr);
    }
}

void GameNetwork::loadPositions(JsonDocument &doc)
{
    timerCounter = doc["timer"].as<int>();
    JsonArray scoreArr = doc["score"].as<JsonArray>();
    lostBallCount = scoreArr[0];
    lostBallCountP2 = scoreArr[1];

    JsonArray ballData = doc["ball"].as<JsonArray>();
    ball.setX(ballData[0].as<double>());
    ball.setY(ballData[1].as<double>());
    ball.setR(ballData[2].as<int>());

    JsonArray p1Data = doc["p1"].as<JsonArray>();
    p1.x = p1Data[0].as<double>();
    p1.y = p1Data[1].as<double>();
    p1.w = p1Data[2].as<int>();
    p1.h = p1Data[3].as<int>();
}

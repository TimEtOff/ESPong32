#include "game/Game.h"

Game::Game(Adafruit_SH110X &display, bool openField, bool exchanged): 
    display(display), ball(display), openField(openField),
    p1(display, 5, ((exchanged ? display.width() : display.height())/2) - 9),
    upBorder(-50, -48, (exchanged ? display.height() : display.width()) * 2 + 100, 50),
    downBorder(-50, (exchanged ? display.width() : display.height()), (exchanged ? display.height() : display.width()) * 2 + 100, 50),
    rightBorder((exchanged ? display.height() : display.width()) + 1, 0, 50, (exchanged ? display.width() : display.height()))
{
    lostBallCount = 0;
    ball.addHitbox(&p1);
    ball.addHitbox(&upBorder);
    ball.addHitbox(&downBorder);
    if (!openField)
        ball.addHitbox(&rightBorder);
}

int timerCounter;

void IRAM_ATTR timerIsr()
{
    timerCounter++;
}

void Game::stopTimer()
{
    if (timer != nullptr)
        timerAlarmDisable(timer);
}

void Game::reset()
{
    lostBallCount = 0;
    p1.x = 5;
    p1.y = display.height()/2 - 9;
    if (timer != nullptr) {
        timerAlarmDisable(timer);
        timerCounter = 0;
    }
}

void Game::move()
{
    //mouvement du joueur
    p1.move();

    //mouvement de la balle
    ball.move();
}

void Game::show(bool time)
{
    if (timerCounter == 0) {
        if (timer == nullptr) {
            timer = timerBegin(0, 80, true); // timer freq = 1MHz (80MHz/80)
            timerAttachInterrupt(timer, &timerIsr, true);
            timerAlarmWrite(timer, 1000000, true); // 1 000 000 ticks ~1 sec
        }
        timerAlarmEnable(timer);
    }
    
    if(timerCounter>increaseSpeed){
        increaseSpeed = timerCounter;
    }

    if(timerCounter%5 == 0 && timerCounter == increaseSpeed){
        ball.setSpeed(ball.getSpeed()+0.2);
        increaseSpeed ++;
    }

    display.clearDisplay();
    p1.show();
    ball.show();
    if (time) {
        display.setCursor(100, 5);
        display.printf("%d:%d", timerCounter/60, timerCounter % 60);
    }
}

int Game::getLostBallCount(){
    return lostBallCount;
}

void Game::calculateLostBall(bool time){
    if(ball.getX() <= 0 - ball.getR()){
        lostBallCount ++;
        ball.reset();
        if(!time){
            timerCounter = 0;
        }
    }
}
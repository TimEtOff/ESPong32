#include "jeu.h"

Jeu::Jeu(Adafruit_SH110X &display, bool openField, bool exchanged): 
    display(display), ball(display), openField(openField),
    p1(display, 5, ((exchanged ? display.width() : display.height())/2) - 9),
    upBorder(-50, -48, (exchanged ? display.height() : display.width()) * 2 + 100, 50),
    downBorder(-50, (exchanged ? display.width() : display.height()), (exchanged ? display.height() : display.width()) * 2 + 100, 50),
    rightBorder((exchanged ? display.height() : display.width()) + 1, 0, 50, (exchanged ? display.width() : display.height()))
{
    balleperdu = 0;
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

void Jeu::stopTimer()
{
    if (timer != nullptr)
        timerAlarmDisable(timer);
}

void Jeu::reset()
{
    balleperdu = 0;
    p1.x = 5;
    p1.y = display.height()/2 - 9;
    if (timer != nullptr) {
        timerAlarmDisable(timer);
        timerCounter = 0;
    }
}

void Jeu::move()
{
    //mouvement du joueur
    p1.move();

    //mouvement de la balle
    ball.move();
}

void Jeu::show(bool time)
{
    if (timerCounter == 0) {
        if (timer == nullptr) {
            timer = timerBegin(0, 80, true); // timer freq = 1MHz (80MHz/80)
            timerAttachInterrupt(timer, &timerIsr, true);
            timerAlarmWrite(timer, 1000000, true); // 1 000 000 ticks ~1 sec
        }
        timerAlarmEnable(timer);
    }
    
    if(timerCounter>augmentevitesse){
        augmentevitesse = timerCounter;
    }

    if(timerCounter%5 == 0 && timerCounter == augmentevitesse){
        ball.setspeed(ball.getspeed()+0.2);
        augmentevitesse ++;
    }

    display.clearDisplay();
    p1.show();
    ball.show();
    if (time) {
        display.setCursor(100, 5);
        display.printf("%d:%d", timerCounter/60, timerCounter % 60);
    }
    display.display();
    delay(1);
}

int Jeu::getballeperdu(){
    return balleperdu;
}

void Jeu::calculeballeperdu(bool time){
    if(ball.getx() <= 0 - ball.getr()){
        balleperdu ++;
        ball.reset();
        if(!time){
            timerCounter = 0;
        }
    }
}
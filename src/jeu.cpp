#include "Joystick.h"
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

void Jeu::move() {
    //mouvement du joueur
    p1.move();

    //mouvement de la balle
    ball.move();
}

void Jeu::show()
{
    display.clearDisplay();
    p1.show();
    ball.show();
    display.display();
    delay(1);
}

int Jeu::getballeperdu(){
    return balleperdu;
}

void Jeu::calculeballeperdu(){
    if(ball.getx() <= 0 - ball.getr()){
        balleperdu ++;
        ball.reset();
    }
}
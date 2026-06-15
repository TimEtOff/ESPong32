#include "Joystick.h"
#include "jeu.h"

// Note: p1 initialisation uses display.width() for y because at this time display is in the wron orientation
Jeu::Jeu(Adafruit_SH110X &display, bool openField) : display(display), ball(display, openField), p1(display, 5, (display.width()/2) - 9) {
    balleperdu = 0;
    ball.addPaddle(&p1);
}

Jeu::Jeu(Jeu &j) : display(j.display), ball(j.ball), p1(j.p1) {
    balleperdu = j.getballeperdu();
}

Jeu::~Jeu(){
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
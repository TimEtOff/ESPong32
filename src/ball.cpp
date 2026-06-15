#include "ball.h"

Ball::Ball(Adafruit_SH110X &display) : display(display) {
    x = 32;
    y = 20;
    r = 3;
}

Ball::Ball(Ball &b) : display(b.display){
    x = b.getx();
    y = b.gety();
    r = b.getr();
}

int Ball::getx(){
    return x;
}

int Ball::gety(){
    return y;
}

int Ball::getr(){
    return r;
}

void Ball::showball(){
    display.fillCircle(x, y, r, SH110X_WHITE);
}

void Ball::moveball(){

}

void Ball::ballreset(){
    x = 32;
    y = 20;
    r = 3;
}
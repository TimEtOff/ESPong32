#include "ball.h"

Ball::Ball() {
    x = 32;
    y = 20;
    r = 3;
}

Ball::Ball(Ball &b){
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
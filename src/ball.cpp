#include "ball.h"

Ball::Ball(Adafruit_SH110X &display, bool openField) : display(display), openField(openField)
{
    reset();
}

Ball::Ball(Ball &b) : display(b.display), openField(b.openField) {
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

int Ball::getDirection()
{
    return direction;
}

void Ball::changeDirection()
{
    bool touchPaddle = false;
    for (Paddle *p : paddles) {
        int ndir = p->inBounds(x, y, r + speed);
        if (ndir >= 0 && !touchBorder && !touchPaddle) {
            direction = - ((direction + ndir) % 360);
            touchPaddle = true;
            touchBorder = true;
        } 
    }

    if (y - r - speed <= 0 || y + r + speed >= display.height()) {
        if (!touchBorder)
            direction = 360 - direction;
        touchBorder = true;
    } else if (!openField && x + r + speed >= display.width()) {
        if (!touchBorder)
            direction = 180 - direction;
        touchBorder = true;
    } else if (!touchPaddle) {
        touchBorder = false;
    }
}

void Ball::setDirection(int dir)
{
    direction = dir % 360;
}

void Ball::move() {
    changeDirection();

    double tangle = direction * M_PI / 180;
    x += speed * cos(tangle);
    y += speed * -sin(tangle);

    // Reset ball if noclipped
    int gap = r*3;
    if (x <= 0 - gap || x >= (openField ? display.width() * 2 : display.width()) + gap ||
        y <= 0 - gap || y >= display.height() + gap)
        reset();
}

void Ball::show() {
    display.fillCircle(x, y, r, SH110X_WHITE);
}

void Ball::reset(){
    x = 32;
    y = 20;
    r = 3;
    speed = 2;
    if (rand() <= 0.5)
        setDirection(0 + (rand() % (int)(75 - 0 + 1)));
    else
        setDirection(285 + (rand() % (int)(360 - 285 + 1)));
}

void Ball::addPaddle(Paddle *p)
{
    paddles.push_back(p);
}

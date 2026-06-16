#include "game/Ball.h"

Ball::Ball(Adafruit_SH110X &display) : display(display)
{
    reset();
}

Ball::Ball(Ball &b) : display(b.display) {
    x = b.getX();
    y = b.getY();
    r = b.getR();
}

double Ball::getX() const {
    return x;
}

void Ball::setX(double nx)
{
    x = nx;
}

double Ball::getY() const {
    return y;
}

void Ball::setY(double ny)
{
    y = ny;
}

int Ball::getR() const {
    return r;
}

void Ball::setR(int nr)
{
    r = nr;
}

int Ball::getDirection() const
{
    return direction;
}

void Ball::changeDirection()
{
    for (Hitbox *h : hitboxes) {
        h->collide(this);
    }
}

void Ball::setDirection(int dir)
{
    direction = dir % 360;
    if (direction == 90 || direction == 270)
        direction++;
}

double Ball::getSpeed()
{
    return speed;
}

void Ball::setSpeed(double nspeed)
{
    speed = nspeed;
}

void Ball::calculateMovement(double *xp, double *yp) {
    double tangle = direction * M_PI / 180;
    *xp = x + speed * cos(tangle);
    *yp = y + speed * -sin(tangle);
}

void Ball::move() {
    changeDirection();

    calculateMovement(&x, &y);

    // Reset ball if noclipped
    /*int gap = r*5;
    if (x <= 0 - gap || x >= (openField ? display.width() * 2 : display.width()) + gap ||
        y <= 0 - gap || y >= display.height() + gap)
        reset();*/
}

void Ball::show(int xoffset) {
    display.fillCircle(x - xoffset, y, r, SH110X_WHITE);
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

void Ball::getJson(JsonArray &pos) const
{
    pos.add(x);
    pos.add(y);
    pos.add(r);
}

void Ball::addHitbox(Hitbox *h)
{
    hitboxes.push_back(h);
}

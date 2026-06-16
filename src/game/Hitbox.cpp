#include "game/Hitbox.h"

bool Hitbox::collisionCheck(Ball *b, int nX, int nY)
{
    if (nY + b->getR() >= y && 
        nY - b->getR() <= y + h &&
        nX + b->getR() >= x && 
        nX - b->getR() <= x + w) {
        
                
        double upDiff = nY + b->getR() - y;
        double downDiff = y + h - nY + b->getR();
        double leftDiff = nX + b->getR() - x;
        double rightDiff = x + w - nX + b->getR();

        if (touching.find(b) == touching.end()) {
            touching.insert(b);
            Touching t;
            if (upDiff <= downDiff && upDiff <= leftDiff && upDiff <= rightDiff)
                t = UP;
            else if (downDiff <= upDiff && downDiff <= leftDiff && downDiff <= rightDiff)
                t = DOWN;
            else if (leftDiff <= upDiff && leftDiff <= downDiff && leftDiff <= rightDiff)
                t = LEFT;
            else if (rightDiff <= upDiff && rightDiff <= downDiff && rightDiff <= leftDiff)
                t = RIGHT;
            touchDirection[b] = t;
        }
        return true;
    } else {
        remove(b);
        return false;
    }
}

void Hitbox::remove(Ball *b)
{
    auto it = touching.find(b);
    if (it != touching.end()) {
        touching.erase(it);
        touchDirection.erase(b);
    }
}

Hitbox::Hitbox(int x, int y, int w, int h) : x(x), y(y), w(w), h(h) {}

void Hitbox::show(Adafruit_SH110X &display, int xoffset, bool fill)
{
    if (fill)
        display.fillRect(x - xoffset, y, w, h, SH110X_WHITE);
    else
        display.drawRect(x - xoffset, y, w, h, SH110X_WHITE);
}

bool Hitbox::collision(Ball *b)
{
    bool res = false;
    double nX = b->getX();
    double nY = b->getY();
    
    //if (collisionCheck(b, nX, nY))
    //    res = true;
    
    if (!res) {
        b->calculateMovement(&nX, &nY);
        if (collisionCheck(b, nX, nY))
            res = true;
    }
    return res;
}

void Hitbox::collide(Ball *b)
{
    if (collision(b)) {
        Touching t = touchDirection[b];
        switch (t) {
            case UP:
                b->setY(y - b->getR());
                b->setDirection(360 - b->getDirection());
                break;
            case DOWN:
                b->setY(y + h + b->getR());
                b->setDirection(360 - b->getDirection());
                break;
            case LEFT:
                b->setX(x - b->getR());
                b->setDirection(180 - b->getDirection());
                break;
            case RIGHT:
                b->setX(x + w + b->getR());
                b->setDirection(180 - b->getDirection());
                break;
        }
    }
}

void Hitbox::getJson(JsonArray &pos) const
{
    pos.add(x);
    pos.add(y);
    pos.add(w);
    pos.add(h);
}

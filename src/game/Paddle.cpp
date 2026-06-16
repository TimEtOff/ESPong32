#include "game/Paddle.h"

Paddle::Paddle(Adafruit_SH110X &display, int x, int y, int w, int h): 
    Hitbox(x, y, w, h), 
    display(display) {}

void Paddle::move()
{
    if(readJoystick(Y_AXIS) == JSUP && y > 0) {
        y -= 2;
    }
    if(readJoystick(Y_AXIS) == JSDOWN && y + h < display.height()){
        y += 2;
    }
}

void Paddle::show(int xoffset)
{
    Hitbox::show(display, xoffset);
}

void Paddle::collide(Ball *b)
{
    if (collision(b)) {
        double relativeIntersectY = abs((y+(h/2)) - b->getY());

        double normalizedRelativeIntersectionY = relativeIntersectY/(h/2);
        int bounceAngle = normalizedRelativeIntersectionY * MAXBOUNCEANGLE;

        Touching t = touchDirection[b];
        switch (t) {
            case UP:
                b->setY(y - b->getR());
                if (b->getDirection() >= 180)
                    b->setDirection(180 - bounceAngle);
                else
                    b->setDirection(bounceAngle);
                break;
            case DOWN:
                b->setY(y + h + b->getR());
                if (b->getDirection() >= 180)
                    b->setDirection(180 + bounceAngle);
                else
                    b->setDirection(360 - bounceAngle);
                break;
            case LEFT:
                b->setX(x - b->getR());
                if (b->getDirection() >= 180)
                    b->setDirection(270 - bounceAngle);
                else
                    b->setDirection(90 + bounceAngle);
                break;
            case RIGHT:
                b->setX(x + w + b->getR());
                if (b->getDirection() >= 270)
                    b->setDirection(270 + bounceAngle);
                else
                    b->setDirection(90 - bounceAngle);
                break;
        }
    }
}

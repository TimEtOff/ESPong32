#include "Paddle.h"

Paddle::Paddle(Adafruit_SH110X &display, int x, int y, int w, int h): display(display), x(x), y(y), w(w), h(h) {}

void Paddle::move()
{
    if(readJoystick(Y_AXIS) == UP && y > 0){
        y -= 2;
    }
    if(readJoystick(Y_AXIS) == DOWN && y + h < display.height()){
        y += 2;
    }
}

void Paddle::show()
{
    display.fillRect(x, y, w, h, SH110X_WHITE);
}

int Paddle::inBounds(int bx, int by, int br)
{
    if (x <= bx + br && bx - br <= x + w &&
        y <= by + br && by - br <= y + h) {
        double relativeIntersectY = (y+(w/2)) - by;

        double normalizedRelativeIntersectionY = abs(relativeIntersectY/(w/2));
        int bounceAngle = normalizedRelativeIntersectionY * MAXBOUNCEANGLE;
        return bounceAngle;
    }
    return -1;
}

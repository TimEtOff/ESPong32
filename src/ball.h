#ifndef BALL_H
#define BALL_H

class Ball
{
private:
    int x, y, r;
public:
    Ball();
    Ball(Ball &b);
    int getx();
    int gety();
    int getr();
};


#endif
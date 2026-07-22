#include "Ball.h"
Ball::Ball(int startX, int startY, float initialSpeed) :
        ballX(startX), ballY(startY),
        dx(0), dy(0), speed(initialSpeed), maxSpeed(2.0f), //3.0f
        gen(random_device()), distribution(0,1)
{
     dx = (distribution(gen) == 0) ? -1 : 1;
     dy = (distribution(gen) == 0) ? -1 : 1;
}

void Ball::move() {
    int step = (speed >= 1.0f) ? static_cast<int>(speed) : 1;

    ballX += dx * step;
    ballY += dy * step;
}

void Ball::reverseX() {
    dx = -dx;
}

void Ball::reverseY() {
    dy = -dy;
}

void Ball::reset(int startX, int startY) {
    ballX = startX;
    ballY = startY;
    speed = 1.0f;

    dx = (distribution(gen) == 0) ? -1 : 1;
    dy = (distribution(gen) == 0) ? -1 : 1;
}

void Ball::setX(int newX) {
    ballX = newX;
}

void Ball::setY(int newY) {
    ballY = newY;
}

void Ball::setDirection(int newDX, int newDY) {
    dx = newDX;
    dy = newDY;
}

void Ball::increaseSpeed(float increment) {
    if (speed < maxSpeed) {
        speed += increment;

        if (speed > maxSpeed) {
            speed = maxSpeed;
        }
    }
}


int Ball::getX() const {
    return ballX;
}

int Ball::getY() const {
    return ballY;
}

int Ball::getDX() const {
    return dx;
}

int Ball::getDY() const {
    return dy;
}

float Ball::getSpeed() const {
    return speed;
}

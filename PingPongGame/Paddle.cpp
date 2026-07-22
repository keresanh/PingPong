#include "Paddle.h"

Paddle::Paddle(int startX, int startY, int h) :
        paddleX(startX), paddleY(startY), height(h) {}

void Paddle::moveUp() {
    paddleY -= 1;
}

void Paddle::moveDown() {
    paddleY += 1;
}

bool Paddle::canMoveUp() const {
    return paddleY > 1;     // gap from the top edge
}

bool Paddle::canMoveDown(int boardHeight) const {
    return (paddleY + height) < (boardHeight - 1);
}

bool Paddle::collidesWithBall(int ballX, int ballY) const {
    bool collisionX = (ballX == paddleX);
    bool collisionY = (ballY >= paddleY) && (ballY < paddleY + height);
    return collisionX && collisionY;
}

int Paddle::getX() const {
    return paddleX;
}

int Paddle::getY() const {
    return paddleY;
}

int Paddle::getHeight() const {
    return height;
}

#include "GameLoop.h"
#include <iostream>

GameLoop::GameLoop(GameBoard &game_board, Paddle &left_paddle, Paddle &right_paddle, Ball &ball, int &scoreL, int &scoreR, std::atomic<bool> &needsRedraw, int &fCounter) :
        gameBoard(game_board), leftPaddle(left_paddle),
        rightPaddle(right_paddle), ball(ball), scoreLeft(scoreL), scoreRight(scoreR), needsRedraw(needsRedraw), frameCounter(fCounter),
        gen(random_device()), distribution(0,1) {}

void GameLoop::update() {
    ball.move();
    checkCollision();
    frameCounter++;
    needsRedraw = true;
}

void GameLoop::checkCollision() {
    int ballX = ball.getX();
    int ballY = ball.getY();
    int ballDX = ball.getDX();

    // upper and lower borders
    if (ballY <= 0) {
        ball.reverseY();
        ball.setY(1); // correction: set to the first playable position
    } else if (ballY >= gameBoard.getHeight() - 1) {
        ball.reverseY();
        ball.setY(gameBoard.getHeight() - 2); // correction: set to the last playable position
    }

    // collision with paddles
    if (leftPaddle.collidesWithBall(ballX, ballY) && ballDX < 0) {
        ball.reverseX();
        ball.setX(leftPaddle.getX() + 1);
        adjustBallAngle(leftPaddle, ballY);
        ball.increaseSpeed(0.1f);
    }
    else if (rightPaddle.collidesWithBall(ballX, ballY) && ballDX > 0) {
        ball.reverseX();
        ball.setX(rightPaddle.getX() - 1);
        adjustBallAngle(rightPaddle, ballY);
        ball.increaseSpeed(0.1f);
    }

    // ball passed beyond the paddle (Goal)
    if (ballX <= 0) {
        scoreRight++;
        resetBall();
    } else if (ballX >= gameBoard.getWidth() - 1) {
        scoreLeft++;
        resetBall();
    }
}

void GameLoop::adjustBallAngle(const Paddle& paddle, int ballY) {
    int newDY;

    int paddleCenter = paddle.getY() + paddle.getHeight() / 2;
    // how far from the paddle's center the ball hit
    int offset = ballY - paddleCenter;

    if (offset < 0) {
        // Hit on the upper part of the paddle -> ball goes up
        newDY = -1;
    } else if (offset > 0) {
        // Hit on the lower part of the paddle -> ball goes down
        newDY = 1;
    } else {
        // Hit exactly in the center. A small random tilt can be applied
        newDY = (distribution(gen) == 0) ? -1 : 1;
    }

    ball.setDirection(ball.getDX(), newDY);
}


void GameLoop::resetBall() {
    int centerX = gameBoard.getWidth() / 2;
    int centerY = gameBoard.getHeight() / 2;
    ball.reset(centerX, centerY);

    int dx = (distribution(gen) == 0) ? -1 : 1;
    int dy = (distribution(gen) == 0) ? -1 : 1;
    ball.setDirection(dx, dy);
}

void GameLoop::updatePaddles(bool leftUp, bool leftDown, bool rightUp, bool rightDown) {
    if (leftUp && leftPaddle.canMoveUp()) {
        leftPaddle.moveUp();
    }
    if (leftDown && leftPaddle.canMoveDown(gameBoard.getHeight())) {
        leftPaddle.moveDown();
    }
    if (rightUp && rightPaddle.canMoveUp()) {
        rightPaddle.moveUp();
    }
    if (rightDown && rightPaddle.canMoveDown(gameBoard.getHeight())) {
        rightPaddle.moveDown();
    }
}



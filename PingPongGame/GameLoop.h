
#ifndef PINGPONGGAME_GAMELOOP_H
#define PINGPONGGAME_GAMELOOP_H
#include <atomic>
#include <random>

#include "Ball.h"
#include "GameBoard.h"
#include "Paddle.h"


/**
 * Updates the ball's position
 * Checks collisions with paddles and boundaries
 * Changes the ball's direction
 * Handles timing delays
 * Signals the Renderer that the frame needs to be redrawn
 */
class GameLoop {
private:
    GameBoard& gameBoard;
    Paddle& leftPaddle;
    Paddle& rightPaddle;
    Ball& ball;

    int& scoreLeft;
    int& scoreRight;
    std::atomic<bool>& needsRedraw;
    int& frameCounter;

    std::random_device random_device;
    std::mt19937 gen;
    std::uniform_int_distribution<> distribution;

public:
    GameLoop(GameBoard &game_board, Paddle &left_paddle, Paddle &right_paddle, Ball &ball,
        int &scoreLeft, int &scoreRight, std::atomic<bool>& needsRedraw, int &frameCounter);

    /**
     * Updates the game state for one frame: moves the ball, checks collisions,
     * increments frame counter, signals that redraw is needed
     */
    void update();

    /**
     * Checks for collisions of the ball with walls, paddles, and goals.
     * If in collision: updates ball direction and position, adjusts speed,
     * and updates scores.
     */
    void checkCollision();

    /**
     * Adjusts the direction of the ball based on where it hits the paddle.
     *
     * @param paddle The paddle that the ball hit.
     * @param ballY The Y-coordinate of the ball at collision.
     */
    void adjustBallAngle(const Paddle& paddle, int ballY);

    /**
     * Resets the ball to the center of the board with a random initial direction.
     */
    void resetBall();

    /**
     * Updates the positions of the paddles based on input flags.
     *
     * @param leftUp True if left paddle should move up.
     * @param leftDown True if left paddle should move down.
     * @param rightUp True if right paddle should move up.
     * @param rightDown True if right paddle should move down.
     */
    void updatePaddles(bool leftUp, bool leftDown, bool rightUp, bool rightDown);
};


#endif //PINGPONGGAME_GAMELOOP_H
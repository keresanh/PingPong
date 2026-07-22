//
// Created by Anhelina on 20.11.2025.
//

#ifndef PINGPONGGAME_PADDLE_H
#define PINGPONGGAME_PADDLE_H
#include "GameBoard.h"

/**
 * Represents a paddle (racket) in the game.
 * Stores position (x, y) and height, and provides movement and collision detection.
 */
class Paddle {
private:
    int paddleX, paddleY;
    int height;

public:
    Paddle(int startX, int startY, int h);

   /**
    * Moves the paddle one unit up.
    */
    void moveUp();
    /**
     * Moves the paddle one unit down.
     */
    void moveDown();

    /**
     * Checks if the paddle can move up within the board boundaries.
     *
     * @param boardHeight Height of the game board.
     * @return true if the paddle can move up, false otherwise.
     */
    bool canMoveUp() const;
    /**
     * Checks if the paddle can down within the board boundaries.
     *
     * @param boardHeight Height of the game board.
     * @return true if the paddle can move down, false otherwise.
     */
    bool canMoveDown(int boardHeight) const;

    /**
     * Checks if the paddle collides with the ball.
     *
     * @param ballX X-coordinate of the ball.
     * @param ballY Y-coordinate of the ball.
     * @return true if the ball collides with the paddle, false otherwise.
     */
    bool collidesWithBall(int ballX, int ballY) const;

    /**
     * @return X-coordinate of the paddle.
     */
    int getX() const;
    /**
     * @return Y-coordinate of the top of the paddle.
     */
    int getY() const;
    /**
     * Returns the height of the paddle.
     */
    int getHeight() const;
};


#endif //PINGPONGGAME_PADDLE_H
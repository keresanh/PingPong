#ifndef PINGPONGGAME_BALL_H
#define PINGPONGGAME_BALL_H
#include <random>

/**
    * Implements the Ball class logic.
    *
    * Responsible for:
    * - Storing ball coordinates (ballX, ballY).
    * - Managing movement direction (dx, dy).
    * - Updating position based on speed (move method).
    * - Handling direction changes (reverseX, reverseY) upon collision.
    *
 **/
class Ball {
private:
    int ballX, ballY;
    int dx, dy;
    float speed;
    const float maxSpeed;

    // Used for randomizing initial direction when starting.
    std::random_device random_device;
    std::mt19937 gen;
    std::uniform_int_distribution<> distribution;

public:
    Ball(int startX, int startY, float speed = 0.5f);

    /**
     * Moves the ball based on its current direction (dx, dy) and speed.
     */
    void move();

    /**
     * Reverses the horizontal direction.
     */
    void reverseX();

    /**
     * Reverses the vertical direction.
     */
    void reverseY();

    /**
     * Resets the ball to the center of the board and sets a random initial direction and base speed.
     * @param startX Center X coordinate.
     * @param startY Center Y coordinate.
     */
    void reset(int startX, int startY);

    void setX(int newX);
    void setY(int newY);

    /**
     * Sets the new direction of the ball.
     */
    void setDirection(int newDX, int newDY);

    /**
     * Increases the ball's speed, up to the maximum limit (maxSpeed).
     * @param increment The value by which to increase the speed.
     */
    void increaseSpeed(float increment);

    int getX() const;
    int getY() const;
    int getDX() const;
    int getDY() const;
    float getSpeed() const;
};

#endif //PINGPONGGAME_BALL_H
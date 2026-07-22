//
// Created by Anhelina on 20.11.2025.
//

#ifndef PINGPONGGAME_RENDERER_H
#define PINGPONGGAME_RENDERER_H
#include <string>

#include "Ball.h"
#include "Paddle.h"

/**
 * @brief Responsible for the visual part of the game.
 *
 * Performs the following:
 * Clears the console
 * Uses ANSI escape sequences
 * Draws game objects (ball, paddles, boundaries)
 * Displays text and scores
 * Redraws the screen on signal from GameLoop
 */
class Renderer {
private:
    const GameBoard& gameBoard;
    const Ball& ball;
    const Paddle& leftPaddle;
    const Paddle& rightPaddle;
    int &scoreLeft;
    int &scoreRight;
    int &frameCounter;

    // ANSI colors
    const std::string COLOR_BALL = "\x1B[91m";      // Red
    const std::string COLOR_PADDLE = "\x1B[92m";    // Green
    const std::string COLOR_WALL = "\x1B[94m";      // Blue
    const std::string COLOR_TEXT = "\x1B[33m";      // Yellow
    const std::string COLOR_RESET = "\x1B[0m";      // Reset

    /**
     * Sets the terminal cursor to the specified position.
     * @param x Column index (0-based).
     * @param y Row index (0-based).
     */
    void setCursorPosition(int x, int y);

public:
    Renderer(const GameBoard& b, const Ball& bl, const Paddle& left, const Paddle& right, int& scoreLeft, int& scoreRight, int& frameCounter);

    /**
     * Clears the terminal screen.
     */
    void clearScreen();

    /**
     * @brief Draws the current state of the game in the terminal.
     *
     * Clears the screen, draws the game board,
     * paddles, and ball and displays the current
     * scores (left, right player) and a timer.
     */
    void drawGame();

    /**
     * The method clears the screen, draws the game board borders,
     * determines the winner based on scores, and displays the result
     * in the center of the screen.
     */
    void drawGameOver();
};


#endif //PINGPONGGAME_RENDERER_H
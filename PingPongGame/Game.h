#ifndef PINGPONGGAME_GAME_H
#define PINGPONGGAME_GAME_H
#include <condition_variable>
#include <thread>

#include "Ball.h"
#include "GameBoard.h"
#include "GameLoop.h"
#include "InputHandler.h"
#include "Paddle.h"
#include "Renderer.h"

/**
    * Responsible for:
    * - Initializing all components (Ball, Paddle, Renderer, GameBoard).
    * - Creating and managing threads (Input, Output, Compute).
    * - Starting and stopping the game execution.
    * - Linking game logic, input processing, and rendering.
    * - Storing and synchronizing the current game state.
    *
**/
class Game {
private:
    GameBoard gameBoard;
    Paddle leftPaddle;
    Paddle rightPaddle;
    Ball ball;

    int scoreLeft;
    int scoreRight;
    const int maxScore;

    GameLoop gameLoop;
    Renderer renderer;

    // Input flags
    std::atomic<bool> leftPaddleUp;
    std::atomic<bool> leftPaddleDown;
    std::atomic<bool> rightPaddleUp;
    std::atomic<bool> rightPaddleDown;
    InputHandler inputHandler;

    // Control flags
    std::atomic<bool> isRunning;
    std::atomic<bool> quitGame;
    std::atomic<bool> needsRedraw;
    int frameCounter;

    std::thread inputThread;
    std::thread computeThread;
    std::thread outputThread;

    std::mutex gameMutex;
    std::condition_variable renderCV;

    /**
     * Handles user keyboard input.
     */
    void inputThreadFunction();

    /**
     * Runs the main game logic (collision, scoring).
     */
    void computeThreadFunction();

    /**
     * Function executed by the output thread. Responsible for drawing the game state.
     */
    void outputThreadFunction();

    /**
     * Checks the current scores against maxScore and sets quitGame/isRunning flags if a win condition is met.
     */
    void checkGameOver();

public:
    Game(int width, int height, int scoreLimit);
    ~Game();

    /**
     * Starts the main game loop, initializing and joining all threads.
     */
    void run();

    /**
     * Stops all threads and resets control flags.
     */
    void stop();
};

#endif //PINGPONGGAME_GAME_H
#include "Game.h"
#include <iostream>

Game::Game(int width, int height, int scoreLimit) :
    gameBoard(width, height),
    leftPaddle(2, height / 2, height / 6),
    rightPaddle(width - 3, height / 2, height / 6),
    ball(width / 2, height / 2),
    scoreLeft(0), scoreRight(0), maxScore(scoreLimit),
    gameLoop(gameBoard, leftPaddle, rightPaddle, ball, scoreLeft, scoreRight, needsRedraw, frameCounter),
    renderer(gameBoard, ball, leftPaddle, rightPaddle,scoreLeft, scoreRight, frameCounter),
    leftPaddleUp(false), leftPaddleDown(false),
    rightPaddleUp(false), rightPaddleDown(false),
    inputHandler(leftPaddleUp, leftPaddleDown, rightPaddleUp, rightPaddleDown, quitGame),
    isRunning(false), quitGame(false),
    needsRedraw(true),
    frameCounter(0) {}

Game::~Game() {
    stop();
}

void Game::run() {
    isRunning = true;
    needsRedraw = true;

    // Initial draw to set up the screen
    renderer.clearScreen();
    renderer.drawGame();

    // Start all three main threads
    inputThread = std::thread(&Game::inputThreadFunction, this);
    computeThread = std::thread(&Game::computeThreadFunction, this);
    outputThread = std::thread(&Game::outputThreadFunction, this);

    if (computeThread.joinable()) {
        computeThread.join();
    }
    renderCV.notify_all();
    if (outputThread.joinable()) {
        outputThread.join();
    }
    inputHandler.stopListening();
    if (inputThread.joinable()) {
        inputThread.join();
    }

    // Display the final game over screen
    renderer.drawGameOver();
    std::cout << std::endl;
}

void Game::stop() {
    isRunning = false;
    quitGame = true;

    renderCV.notify_all();

    if (inputThread.joinable()) {
        inputThread.join();
    }
    if (computeThread.joinable()) {
        computeThread.join();
    }
    if (outputThread.joinable()) {
        outputThread.join();
    }
}

void Game::inputThreadFunction() {
    inputHandler.startListening();
}

void Game::computeThreadFunction() {
    using namespace std::chrono;
    const int targetFPS = 20;
    const milliseconds frameTime(1000 / targetFPS);

    while (isRunning.load() && !quitGame.load()) {
        auto frameStart = steady_clock::now();
        {
            std::unique_lock<std::mutex> lock(gameMutex);

            // Updating racket positions based on input
            gameLoop.updatePaddles(
                leftPaddleUp.load(),
                leftPaddleDown.load(),
                rightPaddleUp.load(),
                rightPaddleDown.load()
            );

            // Reset input flags
            leftPaddleUp = false;
            leftPaddleDown = false;
            rightPaddleUp = false;
            rightPaddleDown = false;

            // Game logic update
            gameLoop.update();

            // Checking the game completion
            checkGameOver();
            needsRedraw = true;
        }
        renderCV.notify_one();

        // FPS control (sleep to match target frame rate)
        auto frameEnd = steady_clock::now();
        auto elapsed = duration_cast<milliseconds>(frameEnd - frameStart);

        if (elapsed < frameTime) {
            std::this_thread::sleep_for(frameTime - elapsed);
        }
    }
    renderCV.notify_all();
}

void Game::outputThreadFunction() {
    while (isRunning.load() && !quitGame.load()) {
        std::unique_lock<std::mutex> lock(gameMutex);

        // Wait for a signal from compute thread or quit signal
        renderCV.wait(lock, [this]() {
            return needsRedraw.load() || quitGame.load();
        });

        if (quitGame.load()) {
            break;
        }

        if (needsRedraw.load()) {
            renderer.drawGame();
            needsRedraw = false;
        }
    }
}

void Game::checkGameOver() {
    // 1. Standard Win: Player reached maxScore AND has a 2-point lead.
    if (scoreLeft >= maxScore && (scoreLeft - scoreRight) >= 2) {
        isRunning = false;
        quitGame = true;
        return; // Left Wins
    }

    if (scoreRight >= maxScore && (scoreRight - scoreLeft) >= 2) {
        isRunning = false;
        quitGame = true;
        return; // Right Wins
    }

    // 2. Deuce Logic: If both players are close to maxScore, or passed it, but the difference is < 2.
    // For example: 3:3, 4:3, 4:4, 5:4. The game continues.
    if (scoreLeft >= maxScore - 1 && scoreRight >= maxScore - 1) { // Наприклад, якщо maxScore=3, це 2:2.
         return;
    }

    // 3. Simple Win: If one player reached maxScore and the other is far behind (e.g., 3:1 when maxScore=3).
    if (scoreLeft >= maxScore || scoreRight >= maxScore) {
        isRunning = false;
        quitGame = true;
    }
}







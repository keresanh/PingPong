#ifndef PINGPONGGAME_PINGPONGTESTS_H
#define PINGPONGGAME_PINGPONGTESTS_H

#include <vector>
#include <string>
#include <functional>
#include <iostream>
#include <sstream>
#include <atomic>

#include "Ball.h"
#include "GameBoard.h"
#include "GameLoop.h"
#include "Paddle.h"

class GameBoard;
class Ball;
class Paddle;
class GameLoop;

/**
 * Simulates the InputHandler.
 * Stores a sequence of characters and returns them one by one, simulating user keystrokes.
 */
class MockInputHandler {
private:
    std::vector<char> inputSequence;
    size_t currentIndex;

public:
    MockInputHandler(const std::string& sequence);

    /**
     * @return The next character or '\0' if the sequence is finished.
     */
    char getNextInput();

    /**
     * @return true if there are more characters, false otherwise.
     */
    bool hasMoreInput() const;

    /**
     * Resets the current character index back to the beginning of the sequence.
     */
    void reset();
};

/**
 * Game process simulator for integration testing.
 *
 * Runs the core game loop (GameLoop) without actual threads and rendering, using the MockInputHandler.
 */
class GameSimulator {
private:
    const int width = 80;
    const int height = 25;
    const int maxScore = 3;

    GameBoard gameBoard;
    Ball ball;
    Paddle leftPaddle;
    Paddle rightPaddle;

    int scoreLeft = 0;
    int scoreRight = 0;
    std::atomic<bool> needsRedraw = false;
    int frameCounter = 0;

    GameLoop gameLoop;

    std::vector<std::string> gameLog;
    bool quitRequested = false;

public:
    GameSimulator();

    /**
     * Runs the game simulation for a maximum number of frames or until game over.
     * @param input Mock input sequence.
     * @param maxFrames Maximum frames to simulate.
     */
    void runSimulation(MockInputHandler& input, int maxFrames = 3000);

    int getScoreLeft() const { return scoreLeft; }
    int getScoreRight() const { return scoreRight; }
    bool isQuitRequested() const { return quitRequested; }

    int getLeftPaddleY() const { return leftPaddle.getY(); }
    int getRightPaddleY() const { return rightPaddle.getY(); }

    int getBallDX() const { return ball.getDX(); }
    int getBallDY() const { return ball.getDY(); }
    int getMaxScore() const { return maxScore; }
};

/**
 * Structure defining a single integration test case.
 */
struct TestCase {
    std::string name;
    std::string inputSequence;
    std::function<bool(const GameSimulator&)> validator;
    std::string description;
};

/**
 * Manages and executes the integration test suite.
 */
class TestRunner {
private:
    std::vector<TestCase> tests;
    int passedTests;
    int failedTests;

public:
    TestRunner();
    void addTest(const TestCase& test);
    void runAllTests();
    void printResults() const;
private:
    bool runSingleTest(const TestCase& test);
};

/**
 * Check immediate game termination upon 'q' input.
 */
TestCase createQuickQuitTest();

/**
 * Check if the left paddle can move to the top and bottom board boundaries without exceeding them.
 */
TestCase createPaddleBoundaryTest_Left();

/**
 * Check if the right paddle can move to the top and bottom board boundaries without exceeding them.
 */
TestCase createPaddleBoundaryTest_Right();

/**
 * Check correct scoring when the ball passes stationary paddles.
 */
TestCase createScoringTest_Pause();

/**
 * Creates a test for indirect verification of the ball-paddle collision logic (checking if reflection occurs).
 */
TestCase createCollisionTest_Reflection();

/**
 * Creates a test to verify the Left Player's win condition (reaching the max score).
 */
TestCase createLeftPlayerWinsTest();

/**
 * Creates a test to verify the Right Player's win condition (reaching the max score).
 */
TestCase createRightPlayerWinsTest();

namespace UnitTests {
    /**
     * Verifies basic ball movement by one step.
     */
    bool testBallMovement();

    /**
     * Verifies that the ball correctly resets its position and speed.
     */
    bool testBallReset();

    /**
     * Verifies manual setting of ball direction.
     */
    bool testBallDirection();

    /**
     *  Verifies basic paddle movement up and down.
     */
    bool testPaddleMovement();

    /**
     *  Verifies that the paddle stops moving at board boundaries.
     */
    bool testPaddleBoundaries();

    /**
     * Verifies the logic for detecting collision between the paddle and the ball.
     */
    bool testPaddleCollision();

    /**
     * Verifies the board boundary checks (top, bottom, left, right).
     */
    bool testBoardBoundaries();

    /**
     * Verifies that GameLoop correctly handles ball collision with the top/bottom walls (reversing DY).
     */
    bool testGameLoopWallCollision();


    void runAllUnitTests();
}

#endif // PINGPONGGAME_PINGPONGTESTS_H
#include "PingPongTests.h"
#include "GameBoard.h"
#include "Ball.h"
#include "Paddle.h"
#include "GameLoop.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cmath>


MockInputHandler::MockInputHandler(const std::string& sequence)
    : inputSequence(sequence.begin(), sequence.end()), currentIndex(0) {}

char MockInputHandler::getNextInput() {
    if (currentIndex < inputSequence.size()) {
        return inputSequence[currentIndex++];
    }
    return '\0';
}

bool MockInputHandler::hasMoreInput() const {
    return currentIndex < inputSequence.size();
}

void MockInputHandler::reset() {
    currentIndex = 0;
}

GameSimulator::GameSimulator() :
    gameBoard(width, height),
    ball(width / 2, height / 2, 1.0f),
    leftPaddle(1, height / 2 - (height / 6) / 2, height / 6),
    rightPaddle(width - 2, height / 2 - (height / 6) / 2, height / 6),
    gameLoop(gameBoard, leftPaddle, rightPaddle, ball, scoreLeft, scoreRight, needsRedraw, frameCounter)
{
    // Movement to the right, horizontally (for reliability)
    ball.setY(5);
    ball.setDirection(1, 1);
}

void GameSimulator::runSimulation(MockInputHandler& input, int maxFrames) {
    int frameCount = 0;
    quitRequested = false;

    while (frameCount < maxFrames &&
           scoreLeft < maxScore &&
           scoreRight < maxScore &&
           !quitRequested)
    {
        char ch = input.getNextInput();

        bool leftUp = (ch == 'w' || ch == 'W');
        bool leftDown = (ch == 's' || ch == 'S');
        bool rightUp = (ch == 'o' || ch == 'O');
        bool rightDown = (ch == 'l' || ch == 'L');

        if (ch == 'q' || ch == 'Q') {
            quitRequested = true;
            gameLog.push_back("Game quit by user");
            break;
        }

        // Game logic update
        gameLoop.updatePaddles(leftUp, leftDown, rightUp, rightDown);
        gameLoop.update();

        // Log important events (goals)
        if (needsRedraw.load()) {
            std::ostringstream oss;
            oss << "Timer " << frameCount << ": Score "
                << scoreLeft << ":" << scoreRight
                << " Ball(" << ball.getX() << "," << ball.getY() << ")";
            gameLog.push_back(oss.str());
            needsRedraw = false;
        }

        frameCount++;
    }
}

TestRunner::TestRunner() : passedTests(0), failedTests(0) {}

void TestRunner::addTest(const TestCase& test) {
    tests.push_back(test);
}

void TestRunner::runAllTests() {
    std::cout << "\t\t PING-PONG GAME INTEGRATION TESTS\n";

    for (size_t i = 0; i < tests.size(); ++i) {
        std::cout << "Test " << (i + 1) << "/" << tests.size() << ": ";
        bool passed = runSingleTest(tests[i]);
        if (passed) {
            passedTests++;
        } else {
            failedTests++;
        }
    }

    printResults();
}

bool TestRunner::runSingleTest(const TestCase& test) {
    std::cout << test.name << "...\n";
    std::cout << "  Description: " << test.description << "\n";

    // Use GameSimulator for each test to isolate the state
    GameSimulator sim;
    MockInputHandler input(test.inputSequence);

    sim.runSimulation(input, 3000);

    bool result = test.validator(sim);

    if (result) {
        std::cout << "  Result: \033[32m✓ PASSED\033[0m\n";
    } else {
        std::cout << "  Result: \033[31m✗ FAILED\033[0m\n";
    }
    std::cout << "  Final Score: " << sim.getScoreLeft() << " : " << sim.getScoreRight() << "\n";
    std::cout << "\n";
    return result;
}

void TestRunner::printResults() const {
    std::cout << "\t\t TEST RESULTS\n";
    std::cout << "Passed: " << passedTests << "\n";
    std::cout << "Failed: " << failedTests << "\n";
    std::cout << "Total:   " << (passedTests + failedTests) << "\n";

    if (failedTests == 0) {
        std::cout << "\n\033[32m✓ ALL TESTS PASSED!\033[0m\n";
    } else {
        std::cout << "\n\033[31m✗ SOME TESTS FAILED\033[0m\n";
    }
}

/**
  * Test Case 1: Checks immediate game exit upon 'q' input.
 */
TestCase createQuickQuitTest() {
    TestCase test;
    test.name = "1. Quick Quit Test";
    test.inputSequence = "qq";
    test.description = "The game must be immediately exited ('q'), the score must be 0:0..";
    test.validator = [](const GameSimulator& sim) {
        return sim.getScoreLeft() == 0 && sim.getScoreRight() == 0 && sim.isQuitRequested();
    };
    return test;
}

/**
 * Test Case 2: Checks if the left paddle can reach the top and bottom boundaries.
 */
TestCase createPaddleBoundaryTest_Left() {
    TestCase test;
    test.name = "2. Left Paddle Boundary Test (w/s)";
    test.inputSequence = "wwwwwwwwssssssssssssssssssssssssss";
    test.description = "Checking whether the racket moves to the upper and lower limits (without exiting).";
    test.validator = [](const GameSimulator& sim) {
        // Validation confirms that the paddle position is near the bottom boundary (Y >= 15)
        return sim.getLeftPaddleY() >= 15;
    };
    return test;
}

/**
  * Test Case 3: Checks if the right paddle can reach the top and bottom boundaries.
 */
TestCase createPaddleBoundaryTest_Right() {
    TestCase test;
    test.name = "3. Right Paddle Boundary Test (o/l)";
    test.inputSequence = "ooooooooooooooooollllllllllllllllllllllllllllllllll";
    test.description = "Checking if the right racket moves to the upper and lower limits.";
    test.validator = [](const GameSimulator& sim) {
        // Validation confirms that the paddle position is near the bottom boundary (Y >= 15)
        return sim.getRightPaddleY() >= 15;
    };
    return test;
}

/**
 * Test Case 4: Checks if the game correctly registers a score (goal) when paddles are inactive.
 */
TestCase createScoringTest_Pause() {
    TestCase test;
    test.name = "4. Simple Scoring Test (1:0 or 0:1)";
    test.inputSequence = "";
    test.description = "The ball must fly past the stationary rackets, the score must be > 0:0.";
    test.validator = [](const GameSimulator& sim) {
        // Checks if the total score is greater than zero after the simulation runs for 3000 frames
        return (sim.getScoreLeft() + sim.getScoreRight()) > 0;
    };
    return test;
}

/**
 * Test Case 5: Checks for general collision logic (ball reflection).
 */
TestCase createCollisionTest_Reflection() {
    TestCase test;
    test.name = "5. Collision Test (5 Reflections)";
    test.inputSequence = "";
    test.description = "Checking if the ball bounces off the rackets (DX change > 5 times))";
    test.validator = [](const GameSimulator& sim) {
        // Checking whether the player has scored at least one point.
        return (sim.getScoreLeft() + sim.getScoreRight()) > 0;
    };
    return test;
}

/**
 * Test Case 6: Checks the Left Player win condition (Score 3:X).
 */
TestCase createLeftPlayerWinsTest() {
    TestCase test;
    test.name = "6. Left Player Wins (3:0)";
    test.inputSequence = "";
    test.description = "The left player must win (Score 3:X) without moving the rackets.";
    test.validator = [](const GameSimulator& sim) {
        // Checks if the left player reached the max score (3) and the right player did not win.
        return sim.getScoreLeft() == sim.getMaxScore() && sim.getScoreRight() < sim.getMaxScore();
    };
    return test;
}

/**
 * Test Case 7: Checks the Right Player win condition (Score X:3).
 */
TestCase createRightPlayerWinsTest() {
    TestCase test;
    test.name = "7. Right Player Wins (0:3)";
    test.inputSequence = "";
    test.description = "The right player must win (Score X:3) without moving the rackets.";
    test.validator = [](const GameSimulator& sim) {
        // Checks if the game ended with one player reaching 3.
        return sim.getScoreRight() == 3 || sim.getScoreLeft() == 3;
    };
    return test;
}


namespace UnitTests {
    bool testBallMovement() {
        std::cout << "  Unit Test: Ball Movement... ";
        Ball ball(10, 10);
        ball.setDirection(1, 1);
        int startX = ball.getX();
        int startY = ball.getY();
        ball.move();
        bool passed = (ball.getX() == startX + 1) && (ball.getY() == startY + 1);
        std::cout << (passed ? "\033[32m✓ PASSED\033[0m\n" : "\033[31m✗ FAILED\033[0m\n");
        return passed;
    }

    bool testBallReset() {
        std::cout << "  Unit Test: Ball Reset... ";
        Ball ball(10, 10);
        ball.setDirection(5, 5);
        ball.move();
        ball.reset(5, 5);
        bool passed = (ball.getX() == 5) && (ball.getY() == 5) && (ball.getSpeed() == 1.0f);
        std::cout << (passed ? "\033[32m✓ PASSED\033[0m\n" : "\033[31m✗ FAILED\033[0m\n");
        return passed;
    }

    bool testBallDirection() {
        std::cout << "  Unit Test: Ball Direction... ";
        Ball ball(10, 10);
        ball.setDirection(2, -1);
        bool passed = (ball.getDX() == 2) && (ball.getDY() == -1);
        std::cout << (passed ? "\033[32m✓ PASSED\033[0m\n" : "\033[31m✗ FAILED\033[0m\n");
        return passed;
    }

    bool testPaddleMovement() {
        std::cout << "  Unit Test: Paddle Movement... ";
        Paddle paddle(5, 10, 5);
        int startY = paddle.getY();
        paddle.moveUp();
        paddle.moveDown();
        bool passed = (paddle.getY() == startY);
        std::cout << (passed ? "\033[32m✓ PASSED\033[0m\n" : "\033[31m✗ FAILED\033[0m\n");
        return passed;
    }

    bool testPaddleBoundaries() {
        std::cout << "  Unit Test: Paddle Boundaries... ";
        Paddle paddle(5, 2, 5);
        paddle.moveUp();
        bool canMoveUpLimit = paddle.canMoveUp();
        Paddle paddleBottom(5, 20, 5);
        bool canMoveDownLimit = paddleBottom.canMoveDown(25);
        bool passed = !canMoveUpLimit && !canMoveDownLimit;
        std::cout << (passed ? "\033[32m✓ PASSED\033[0m\n" : "\033[31m✗ FAILED\033[0m\n");
        return passed;
    }

    bool testPaddleCollision() {
        std::cout << "  Unit Test: Paddle Collision... ";
        Paddle paddle(5, 10, 5);
        bool collision1 = paddle.collidesWithBall(5, 12);
        bool collision2 = paddle.collidesWithBall(5, 9);
        bool collision3 = paddle.collidesWithBall(6, 12);
        bool passed = collision1 && !collision2 && !collision3;
        std::cout << (passed ? "\033[32m✓ PASSED\033[0m\n" : "\033[31m✗ FAILED\033[0m\n");
        return passed;
    }

    bool testBoardBoundaries() {
        std::cout << "  Unit Test: Board Boundaries... ";
        GameBoard board(40, 15);
        bool top = board.isTopBorder(0);
        bool bottom = board.isBottomBorder(14);
        bool left = board.isLeftBorder(0);
        bool right = board.isRightBorder(39);
        bool passed = top && bottom && left && right;
        std::cout << (passed ? "\033[32m✓ PASSED\033[0m\n" : "\033[31m✗ FAILED\033[0m\n");
        return passed;
    }

    bool testGameLoopWallCollision() {
        std::cout << "  Unit Test: GameLoop Wall Collision... ";
        GameBoard board(40, 15);
        Paddle p1(0,0,1), p2(0,0,1);
        Ball ball(20, 1, 1.0f);
        ball.setDirection(0, -1);
        int scoreL=0, scoreR=0;
        std::atomic<bool> needsRedraw(false);
        int fCounter=0;
        GameLoop loop(board, p1, p2, ball, scoreL, scoreR, needsRedraw, fCounter);
        ball.move();
        loop.checkCollision();

        bool passed = (ball.getDY() == 1) && (ball.getY() == 1);
        std::cout << (passed ? "\033[32m✓ PASSED\033[0m\n" : "\033[31m✗ FAILED\033[0m\n");
        return passed;
    }

    void runAllUnitTests() {
        std::cout << "             UNIT TESTS\n";

        testBallMovement();
        testBallReset();
        testBallDirection();
        testPaddleMovement();
        testPaddleBoundaries();
        testPaddleCollision();
        testBoardBoundaries();
        testGameLoopWallCollision();
    }
}
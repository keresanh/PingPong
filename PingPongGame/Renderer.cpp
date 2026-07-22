#include "Renderer.h"

#include <iostream>
#include <sstream>

Renderer::Renderer(const GameBoard &board, const Ball &b, const Paddle &leftP, const Paddle &rightP, int &scoreL, int &scoreR, int &fCounter) :
        gameBoard(board), ball(b),
        leftPaddle(leftP), rightPaddle(rightP),
        scoreLeft(scoreL), scoreRight(scoreR), frameCounter(fCounter) {}

void Renderer::clearScreen() {
    std::cout << "\033[2J\033[H";
    std::cout.flush();
}

void Renderer::drawGame() {
    std::stringstream buffer;
    buffer << "\033[2J\033[H";

    int width = gameBoard.getWidth();
    int height = gameBoard.getHeight();

    std:: vector<std::vector<char>> frame(height, std::vector<char>(width, ' '));
    // upper, lower borders
    for (int x = 0; x < width; ++x) {
        frame[0][x] = '=';
        frame[height - 1][x] = '=';
    }
    // left, right borders
    for (int y = 0; y < height; ++y) {
        frame[y][0] = '|';
        frame[y][width - 1] = '|';
    }
    // center line
    for (int y = 1; y < height - 1; ++y) {
       frame[y][width / 2] = '|';
    }

    for (int i = 0; i < leftPaddle.getHeight(); ++i) {
        int x = leftPaddle.getX();
        int y = leftPaddle.getY() + i;
        if (y >= 0 && y < height && x >= 0 && x < width) {
            frame[y][x] = '#';
        }
    }

    for (int i = 0; i < rightPaddle.getHeight(); ++i) {
        int x = rightPaddle.getX();
        int y = rightPaddle.getY() + i;
        if (y >= 0 && y < height && x >= 0 && x < width) {
            frame[y][x] = '#';
        }
    }

    int ballX = ball.getX();
    int ballY = ball.getY();
    if (ballY >= 0 && ballY < height && ballX >= 0 && ballX < width) {
        frame[ballY][ballX] = 'O';
    }

    // write what is in the frame to the buffer; y == row, x == col
    for (int y = 0; y < height; ++y) {
        buffer << "\r";
        for (int x = 0; x < width; ++x) {
            char cell = frame[y][x];

            // Applying colors
            if (cell == '=' || cell == '|') {
                buffer << COLOR_WALL << cell << COLOR_RESET;
            } else if (cell == '#') {
                buffer << COLOR_PADDLE << cell << COLOR_RESET;
            } else if (cell == 'O') {
                buffer << COLOR_BALL << cell << COLOR_RESET;
            } else {
                buffer << cell;     // Spaces or other characters without color
            }
        }
        buffer << "\n";
    }

    buffer << "\n";
    std::string scoreText = "Score Left: " + std::to_string(scoreLeft) +
                           " | Score Right: " + std::to_string(scoreRight);
    // Timer
    std::string timerText = "Timer: " + std::to_string(frameCounter);

    int padding = (width - scoreText.length()) / 2;
    buffer << "\r";
    for (int i = 0; i < padding; ++i) buffer << " ";
    buffer << scoreText;
    buffer << "\n";

    int paddingTimer = (width - timerText.length()) / 2;
    buffer << "\r";
    for (int i = 0; i < paddingTimer; ++i) buffer << " ";
    buffer << timerText;

    // write all from buffer
    std::cout << buffer.str();
    std::cout.flush();
}

void Renderer::drawGameOver() {
    std::stringstream buffer;
    buffer << "\033[2J\033[H";

    int width = gameBoard.getWidth();
    int height = gameBoard.getHeight();

    std::vector<std::vector<char>> frame(height, std::vector<char>(width, ' '));
    // upper + lowers borders
    for (int x = 0; x < width; ++x) {
        frame[0][x] = '=';
        frame[height - 1][x] = '=';
    }
    // verticals borders; left + right
    for (int y = 0; y < height; ++y) {
        frame[y][0] = '|';
        frame[y][width - 1] = '|';
    }

    // write what is located in the frame to the buffer; y == row, x == col
    for (int y = 0; y < height; ++y) {
        buffer << "\r";
        for (int x = 0; x < width; ++x) {
            if (y == 0 || y == height - 1 || x == 0 || x == width - 1) {
                buffer << COLOR_WALL << '=' << COLOR_RESET;
            } else {
                buffer << ' ';
            }
        }
        buffer << "\n";
    }

    buffer << "\n";
    std::string winner;
    if (scoreLeft > scoreRight) {
        winner = "LEFT WINS!";
    } else if (scoreLeft < scoreRight) {
        winner = "RIGHT WINS!";
    } else {
        winner = "DRAW!";
    }

    // set winner in the frame center
    int midY = height / 2;
    int midX = (width - winner.length()) / 2;

    std::cout << buffer.str();

    setCursorPosition(midX, midY);
    std::cout << COLOR_TEXT << winner << COLOR_RESET;

    // move the cursor to the end of the field (below the points)
    setCursorPosition(0, height + 1);

    std::cout.flush();
}

void Renderer::setCursorPosition(int x, int y) {
    // +1, because terminal starts with (1,1), and not (0,0)
    std::cout << "\033[" << (y + 1) << ";" << (x + 1) << "H";
}
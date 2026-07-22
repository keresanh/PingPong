#include "GameBoard.h"
GameBoard::GameBoard(int w, int h) :
    width(w), height(h) {}

int GameBoard::getWidth() const {
    return width;
}

int GameBoard::getHeight() const {
    return height;
}

bool GameBoard::isWithinBounds(int x, int y) const {
    return (x >= 0 && x < width) && (y >= 0 && y < height);
}

bool GameBoard::isTopBorder(int y) const {
    return y == 0;
}

bool GameBoard::isBottomBorder(int y) const {
    return y == height - 1;
}

bool GameBoard::isLeftBorder(int x) const {
    return x == 0;
}

bool GameBoard::isRightBorder(int x) const {
    return x == width - 1;
}

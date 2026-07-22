//
// Created by Anhelina on 20.11.2025.
//

#ifndef PINGPONGGAME_GAMEBOARD_H
#define PINGPONGGAME_GAMEBOARD_H

/**
 * Represents the game board with a defined width and height.
 * Provides methods to check board boundaries.
 */
class GameBoard {
private:
    int width;
    int height;

public:
    GameBoard(int w, int h);

    /**
     * @return the width of the game board.
     */
    int getWidth() const;
    /**
     * @return the height of the game board.
     */
    int getHeight() const;

    /**
     * Checks if the given coordinates are within the board boundaries.
     *
     * @param x X-coordinate to check.
     * @param y Y-coordinate to check.
     * @return true if (x, y) is inside the board; false otherwise.
     */
    bool isWithinBounds(int x, int y) const;

    /**
     * Checks if the given Y-coordinate is at the top border.
     * @param y Y-coordinate to check.
     * @return true if y is at the top border; false otherwise.
     */
    bool isTopBorder(int y) const;
    /**
     * Checks if the given Y-coordinate is at the bottom border.
     * @param y Y-coordinate to check.
     * @return true if y is at the bottom border; false otherwise.
     */
    bool isBottomBorder(int y) const;
    /**
     * Checks if the given Y-coordinate is at the left border.
     * @param y Y-coordinate to check.
     * @return true if y is at the left border; false otherwise.
     */
    bool isLeftBorder(int x) const;
    /**
     * Checks if the given Y-coordinate is at the right border.
     * @param y Y-coordinate to check.
     * @return true if y is at the right border; false otherwise.
     */
    bool isRightBorder(int x) const;
};


#endif //PINGPONGGAME_GAMEBOARD_H
//
// Created by Anhelina on 20.11.2025.
//

#ifndef PINGPONGGAME_INPUTHANDLER_H
#define PINGPONGGAME_INPUTHANDLER_H
#include <atomic>

/**
 * Class for handling user input in a separate thread.
 * Responsibilities:
 * Enabling raw mode
 * Reading keys without requiring ENTER
 * Processing key presses (up/down/Q)
 * Signaling the game about player actions
 * Runs in parallel with game logic and rendering
 */
class InputHandler {
private:
    std::atomic<bool>& leftPaddleUp;
    std::atomic<bool>& leftPaddleDown;
    std::atomic<bool>& rightPaddleUp;
    std::atomic<bool>& rightPaddleDown;
    std::atomic<bool>& quitGame;

public:
    InputHandler(std::atomic<bool>& leftUp, std::atomic<bool>& leftDown, std::atomic<bool>& rightUp, std::atomic<bool>& rightDown, std::atomic<bool>& quit);

    /**
     * Enables or disables raw mode in the terminal.
     *
     * @param enable If true, sets terminal to raw mode; if false, disables raw mode.
     */
    static void setRawMode(bool enable);

    /**
     * Listens for keyboard input in a loop until quitGame is true.
     * Updates atomic flags for paddle movement and quitting based on key pressed:
     * - 'w' / 'W': move left paddle up
     * - 's' / 'S': move left paddle down
     * - 'o' / 'O': move right paddle up
     * - 'l' / 'L': move right paddle down
     * - 'q' / 'Q': quit game
     */
    void startListening();

    /**
     * Stops listening for input by setting quitGame flag to true.
     */
    void stopListening();
};


#endif //PINGPONGGAME_INPUTHANDLER_H
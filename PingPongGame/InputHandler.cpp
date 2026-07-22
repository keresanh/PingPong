#include "InputHandler.h"

#include <iostream>
#include <thread>

InputHandler::InputHandler(std::atomic<bool>& leftUp, std::atomic<bool>& leftDown, std::atomic<bool>& rightUp, std::atomic<bool>& rightDown, std::atomic<bool>& quit)
        : leftPaddleUp(leftUp), leftPaddleDown(leftDown),
          rightPaddleUp(rightUp), rightPaddleDown(rightDown),
          quitGame(quit) {}

void InputHandler::setRawMode(bool enable) {
    if (enable) {
        system("stty raw");
    } else {
        system("stty -raw");
    }
}

void InputHandler::startListening() {
    while (!quitGame.load()) {
        int c = std::getchar();
        if (c != EOF) {
            switch (c) {
                case 'w': case 'W': leftPaddleUp = true;
                    break;
                case 's': case 'S': leftPaddleDown = true;
                    break;
                case 'o': case 'O': rightPaddleUp = true;
                    break;
                case 'l': case 'L': rightPaddleDown = true;
                    break;
                case 'q': case 'Q': quitGame = true;
                    break;
                default:
                    break;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

void InputHandler::stopListening() {
    quitGame = true;
}


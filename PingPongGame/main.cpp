#include <cstring>
#include <iostream>

#include "ArgParser.h"
#include "Game.h"
#include "InputHandler.h"

int main(int argc, char *argv[]) {
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--help") == 0) {
            ArgParser::showHelp();
            return 0;
        }
    }

    try {
        InputHandler::setRawMode(true);

        ProgramArguments arguments = ArgParser::parseArguments(argc, argv);

        //.....game ....
        Game game(arguments.width, arguments.height, arguments.scoreLimit);
        game.run();

        InputHandler::setRawMode(false);

    } catch (const std::exception& e) {
        InputHandler::setRawMode(false);
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    // set_raw(false);
    return 0;
}
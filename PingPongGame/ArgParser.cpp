#include "ArgParser.h"

#include <cstring>
#include <iostream>
#include <string>

ArgParser::ArgParser(){}

int ArgParser::convertStrToInt(int *res, const char *str) {
    if (str == nullptr) {
        std::cerr << "Null string passed" << std::endl;
        return -1;
    }
    if (str[0] == '\0') {
        std::cerr << "Empty string passed" << std::endl;
        return -1;
    }

    try {
        *res = std::stoi(str);
    } catch (const std::invalid_argument &e) {
        std::cerr << "Invalid argument " << std::endl;
        return -1;
    } catch (const std::out_of_range &e) {
        std::cerr << "Out of range " << std::endl;
        return -2;
    }
    return 0;
}

bool ArgParser::validateArg(ProgramArguments &arg) {
    bool ok = true;
    // Validate width
    if (arg.width < WIDTH_MIN || arg.width > WIDTH_MAX) {
        arg.width = WIDTH_DEFAULT;
        ok = false;
    }
    // Validate height
    if (arg.height < HEIGHT_MIN || arg.height > HEIGHT_MAX) {
        arg.height = HEIGHT_DEFAULT;
        ok = false;
    }
    // Validate aspect ratio (width/height)
    double aspect = static_cast<double>(arg.width) / arg.height;
    if (aspect < ASPECT_MIN || aspect > ASPECT_MAX) {
        arg.width = WIDTH_DEFAULT;
        arg.height = HEIGHT_DEFAULT;
        ok = false;
    }
    // Validate score limit
    if (arg.scoreLimit < 1) {
        arg.scoreLimit = SCORELIMIT_DEFAULT;
        ok = false;
    }
    return ok;
}

ProgramArguments ArgParser::parseArguments(int argc, char *argv[]) {
    ProgramArguments parseArgs {
        WIDTH_DEFAULT,
        HEIGHT_DEFAULT,
        SCORELIMIT_DEFAULT};

    for (int i = 1; i < argc; ++i) {
        int tmp;
        // Skip arguments that don't start with '-'
        if (argv[i][0] != '-') continue;

        // Check if a value is specified for the current parameter.
        if (i + 1 >= argc) {
            std::cerr << "No value provided for " << argv[i] << "\n";
            continue;
        }

        if (strcmp(argv[i], "-w") == 0 || strcmp(argv[i], "--width") == 0) {
            if (convertStrToInt(&tmp, argv[i + 1]) == 0) {
                parseArgs.width = tmp;
                i++;
            }
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--height") == 0) {
            if (convertStrToInt(&tmp, argv[i + 1]) == 0) {
                parseArgs.height = tmp;
                i++;
            }
        } else if (strcmp(argv[i], "-b") == 0 || strcmp(argv[i], "--batches") == 0) {
            if (convertStrToInt(&tmp, argv[i + 1]) == 0) {
                parseArgs.scoreLimit = tmp;
                i++;
            }
        }
    }

    validateArg(parseArgs);
    return parseArgs;
}

void ArgParser::showHelp() {
    std::cout << "### Ping-Pong Game ###\n\n";

    std::cout << "### Game Controls ###\n";
    std::cout << "LeftPaddle -> Player 1 \n";
    std::cout << "\t UP: 'w' 'W' \n";
    std::cout << "\t DOWN: 's' 'S' \n\n";

    std::cout << "RightPaddle -> Player 2 \n";
    std::cout << "\t UP: 'o' 'O' \n";
    std::cout << "\t DOWN: 'l' 'L' \n\n";

    std::cout << "Quit Game: 'q' 'Q' \n\n";

    std::cout << "Usage: ./PingPong [options] \n";
    std::cout << "### Options ### \n";
    std::cout << "\t --help \t\t\t Show this help message.\n\n";
    std::cout << "\t -w, --width <number> \t\t Set the game board width.\n";
    std::cout << "\t\t Default width " << WIDTH_DEFAULT << " | Min width: " << WIDTH_MIN << " | Max width: " << WIDTH_MAX << " \n\n";

    std::cout << "\t -h, --height <number> \t\t Set the game board height.\n";
    std::cout << "\t\t Default height " << HEIGHT_DEFAULT << " | Min height: " << HEIGHT_MIN << " | Max height: " << HEIGHT_MAX << " \n\n";

    std::cout << "\t -b, --batches <number> \t Set the score limit to win the game.\n";
    std::cout << "\t\t Default " << SCORELIMIT_DEFAULT << " | Min: 1\n\n";

    std::cout << "Example: \n";
    std::cout << "\t ./PingPong \t\t\t Use default parameters. \n";
    std::cout << "\t ./PingPong -w 50 -h 20 \t Use default batches. \n";
    std::cout << "\t ./PingPong -w 50 -h 20 -b 5 \n";
    std::cout << "\t ./PingPong --width 80 --height 25 --batches 7 \n";
}
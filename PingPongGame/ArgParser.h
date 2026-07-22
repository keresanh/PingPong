#ifndef PINGPONGGAME_ARGPARSER_H
#define PINGPONGGAME_ARGPARSER_H

/**
    * Class responsible for parsing and validating command line arguments.
    *
    * Handles:
    * - Parsing arguments like -w, -h, -b (--width, --height, --batches).
    * - Processing the --help argument to display usage instructions.
    * - Checking the correctness of input values against defined constraints.
    * - Setting up initial game parameters (board size, score limit).
**/

#define WIDTH_DEFAULT 80
#define WIDTH_MIN 20
#define WIDTH_MAX 120
#define HEIGHT_DEFAULT 25
#define HEIGHT_MIN 10
#define HEIGHT_MAX 60
#define SCORELIMIT_DEFAULT 3
#define ASPECT_MIN 2.0
#define ASPECT_MAX 6.0

/**
 * Structure to hold the parsed command line arguments.
 */
struct ProgramArguments {
    int width, height, scoreLimit;
};


/**
 * Constructs with default game parameters.
 */
class ArgParser {
private:

/**
 * Converts a string to an integer, providing error handling.
 * @param res Pointer to store the resulting integer.
 * @param str The string to convert.
 * @return 0 on success, -1 on conversion error (invalid argument), -2 on out of range.
 */
    static int convertStrToInt(int *res, const char *str);

/**
 * Validates the game parameters for acceptable ranges and aspect ratio.
 * @param arg Reference to the ProgramArguments structure.
 * @return True if all parameters are within bounds, false if one or more had to be reset to default.
 */
    static bool validateArg(ProgramArguments &arg);

public:
    ArgParser();

/**
 * Parses command line arguments to configure the game.
 *
 * Supports short (-w, -h, -b) and long (--width, --height, --batches) options.
 * @param argc Argument count.
 * @param argv Argument vector.
 * @return ProgramArguments structure with validated parameters.
 */
    static ProgramArguments parseArguments(int argc, char *argv[]);

/**
 * Displays the help message, game controls, and command line options.
 */
    static void showHelp();
};


#endif //PINGPONGGAME_ARGPARSER_H
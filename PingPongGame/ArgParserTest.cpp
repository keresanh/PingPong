#include "ArgParserTest.h"

#include <iostream>
#include <ostream>
#include "ArgParser.h"

/**
 * Helper function to compare actual and expected program arguments.
 *
 * @param testName Test name.
 * @param actual Actual result returned by ArgParser.
 * @param expected Expected result.
 * @return true if all results (width, height, scoreLimit) match, false otherwise.
 */
bool check(const std::string& testName, const ProgramArguments& actual, const ProgramArguments& expected) {
    bool ok = (actual.width == expected.width) &&
              (actual.height == expected.height) &&
              (actual.scoreLimit == expected.scoreLimit);

    if (ok) {
        std::cout << "[ OK   ] " << testName << std::endl;
    } else {
        std::cout << "[ FAIL ] " << testName << std::endl;
        std::cout << "\tExpected: W=" << expected.width
                  << ", H=" << expected.height
                  << ", B=" << expected.scoreLimit << std::endl;
        std::cout << "\tActually:  W=" << actual.width
                  << ", H=" << actual.height
                  << ", B=" << actual.scoreLimit << std::endl;
    }
    return ok;
}

/**
 * Test suite for checking the correctness of the ArgParser class.
 *
 * Checks various scenarios: default values, valid and invalid inputs, boundary values,
 * missing parameters, and aspect ratio constraint.
 */
void testArgParser() {
    std::cout << "\t\t TESTING ARGPARSER\n";

    // Test 1: Default values
    const char* argv1[] = { (char*)"./PingPongGame" };
    ProgramArguments actual1 = ArgParser::parseArguments(1, (char**)argv1);
    ProgramArguments expected1 = {WIDTH_DEFAULT, HEIGHT_DEFAULT, SCORELIMIT_DEFAULT};
    check("1. Default values ", actual1, expected1);

    // Test 2: Long Options (--width, --height, --batches)
    // Checking for valid values and long names
    const char* argv2[] = { (char*)"./PingPongGame", (char*)"--width", (char*)"100", (char*)"--height", (char*)"20", (char*)"--batches", (char*)"5" };
    ProgramArguments actual2 = ArgParser::parseArguments(7, (char**)argv2);
    ProgramArguments expected2 = {100, 20, 5};
    check("2. Long options (100x20x5) ", actual2, expected2);

    // Test 3: Short Options (-w, -h, -b)
    // Checking for valid values and short names
    const char* argv3[] = { (char*)"./PingPongGame", (char*)"-w", (char*)"40", (char*)"-h", (char*)"16", (char*)"-b", (char*)"2" };
    ProgramArguments actual3 = ArgParser::parseArguments(7, (char**)argv3);
    ProgramArguments expected3 = {40, 16, 2};
    check("3. Short Options (40x16x2)", actual3, expected3);

    // Test 4: Incorrect minimums (w=5, h=5, b=0)
    const char* argv4[] = { (char*)"./PingPongGame", (char*)"-w", (char*)"5", (char*)"-h", (char*)"5", (char*)"-b", (char*)"0" };
    ProgramArguments actual4 = ArgParser::parseArguments(7, (char**)argv4);
    ProgramArguments expected4 = {WIDTH_DEFAULT, HEIGHT_DEFAULT, SCORELIMIT_DEFAULT};
    check("4. Incorrect minimums ", actual4, expected4);

    // Test 5: Incorrect type (W=abc)
    // ArgParser should ignore "abc" and leave the default w=80. h=40 is valid.
    const char* argv5[] = { (char*)"./PingPongGame", (char*)"-w", (char*)"abc", (char*)"-h", (char*)"40" };
    ProgramArguments actual5 = ArgParser::parseArguments(5, (char**)argv5);
    ProgramArguments expected5 = {WIDTH_DEFAULT, 40, SCORELIMIT_DEFAULT};
    check("5. Incorrect type (w=abc, h=40) ", actual5, expected5);

    // Test 6: Missing value (-w without number)
    // The "-w" argument will be ignored because i+1 >= argc (is there a value after the key). Returning defaults.
    const char* argv6[] = { (char*)"./PingPongGame", (char*)"-w" };
    ProgramArguments actual6 = ArgParser::parseArguments(2, (char**)argv6);
    ProgramArguments expected6 = {WIDTH_DEFAULT, HEIGHT_DEFAULT, SCORELIMIT_DEFAULT};
    check("6. Missing value (-w) ", actual6, expected6);

    // Test 7: Aspect Check (w=40, h=20)
    // Aspect 40/20 = 2.0 ASPECT_MIN=2.0
    const char* argv7[] = { (char*)"./PingPongGame", (char*)"-w", (char*)"40", (char*)"-h", (char*)"20" };
    ProgramArguments actual7 = ArgParser::parseArguments(5, (char**)argv7);
    ProgramArguments expected7 = {40, 20, SCORELIMIT_DEFAULT};
    check("7. Aspect 2.0 (40x20) ", actual7, expected7);

    // Test 8: Incorrect aspect (w=40, h=30)
    // Aspect 40/30 = 1.33 this is less than ASPECT_MIN = 2.0, returning defaults.
    const char* argv8[] = { (char*)"./PingPongGame", (char*)"-w", (char*)"40", (char*)"-h", (char*)"30" };
    ProgramArguments actual8 = ArgParser::parseArguments(5, (char**)argv8);
    ProgramArguments expected8 = {WIDTH_DEFAULT, HEIGHT_DEFAULT, SCORELIMIT_DEFAULT};
    check("8. Aspect 1.33 (40x30)", actual8, expected8);
}


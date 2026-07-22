
#include <iostream>

#include "ArgParserTest.h"
#include "PingPongTests.h"

void addAllIntegrationTests(TestRunner& runner) {
    runner.addTest(createQuickQuitTest());
    runner.addTest(createPaddleBoundaryTest_Left());
    runner.addTest(createPaddleBoundaryTest_Right());
    runner.addTest(createScoringTest_Pause());
    runner.addTest(createCollisionTest_Reflection());
    runner.addTest(createLeftPlayerWinsTest());
    runner.addTest(createRightPlayerWinsTest());
}

int main() {
    UnitTests::runAllUnitTests();

    std::cout << "" << "\n";
    testArgParser();

    TestRunner runner;
    addAllIntegrationTests(runner);
    runner.runAllTests();

    return  0;

}

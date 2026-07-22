#cmake_minimum_required(VERSION 4.0)
cmake_minimum_required(VERSION 3.5)
project(PingPongGame)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread")
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(PingPongGame main.cpp
        Game.cpp
        Paddle.cpp
        Renderer.cpp
        Ball.cpp
        GameBoard.cpp
        InputHandler.cpp
        ArgParser.cpp
        GameLoop.cpp)

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)
target_link_libraries(PingPongGame Threads::Threads)

add_executable(PingPongTest
        test_main.cpp
        ArgParserTest.cpp
        PingPongTests.cpp

        Ball.cpp
        Paddle.cpp
        GameBoard.cpp
        GameLoop.cpp
        ArgParser.cpp
        ArgParser.h
)

target_link_libraries(PingPongTest
        Threads::Threads
)

if ( CMAKE_CXX_COMPILER_ID MATCHES "Clang|AppleClang|GNU" )
    target_compile_options( PingPongTest PRIVATE -Wall -Wextra -Wunreachable-code -Wpedantic)
endif()

if ( CMAKE_CXX_COMPILER_ID MATCHES "Clang|AppleClang|GNU" )
    target_compile_options( PingPongGame PRIVATE -Wall -Wextra -Wunreachable-code -Wpedantic)
endif()
if ( CMAKE_CXX_COMPILER_ID MATCHES "MSVC" )
    target_compile_options( PingPongGame PRIVATE /W4 )
endif()

if (${CMAKE_VERSION} VERSION_GREATER 3.5)
    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT PingPongGame)
endif()
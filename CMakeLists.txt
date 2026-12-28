cmake_minimum_required(VERSION 3.16)
project(chess LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_REQUIRED_STANDARD ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(chess
    src/main.cpp
    src/Game.cpp
    src/Board.cpp
    src/Pawn.cpp
    src/Rook.cpp
    src/Knight.cpp
    src/Bishop.cpp
    src/Queen.cpp
    src/King.cpp
)

target_include_directories(chess PRIVATE include)

target_compile_options(chess PRIVATE -Wall -Wextra -Wpedantic)

cmake_minimum_required(VERSION 4.3)
project(BoardGames)

set(CMAKE_CXX_STANDARD 20)

add_executable(BoardGames main.cpp
        XO_Game.cpp
        XO_Game.h
        BoardGame_Framework.cpp
        BoardGame_Framework.h
        XO_Windows.cpp)

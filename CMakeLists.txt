cmake_minimum_required(VERSION 4.3)
project(BoardGames)

set(CMAKE_CXX_STANDARD 20)

add_executable(BoardGames
        main.cpp
        XO_Game.cpp
        XO_Game.h
        Memory_XO_Game.cpp
        Memory_XO_Game.h
        BoardGame_Framework.h
        Numerical_Game9.cpp
        Numerical_Game9.h
		SUS_Game.h
		SUS_Game.cpp 
		Four_IAR.h
		Four_IAR.cpp
)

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
        FourByFour_Game7.cpp
        FourByFour_Game7.h
        Pyramid_Game8.cpp
        Pyramid_Game8.h
        Misere_Game.cpp
        Misere_Game.h
        6Diamond_Game.cpp
        6Diamond_Game.h
        Infinity_Game11.cpp
        Infinity_Game11.h
        Numerical_Game9.h
        FiveByFiveXO_Game3.cpp
        FiveByFiveXO_Game3.h
        WordMatching_Game4.cpp
        WordMatching_Game4.h
        GUI_Menu.cpp)

configure_file(${CMAKE_SOURCE_DIR}/dic.txt ${CMAKE_BINARY_DIR}/dic.txt COPYONLY)
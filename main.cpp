#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Memory_XO_Game.h"
#include "Numerical_Game9.h"
#include "FourByFour_Game7.h"
#include "Pyramid_Game8.h"
#include "Misere_Game.h"
#include "6Diamond_Game.h"
#include "SUS_Game.h"
#include "Four_IAR.h"
#include "Infinity_Game11.h"
#include <iostream>
#include "FiveByFiveXO_Game3.h"
#include "WordMatching_Game4.h"

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_memory_xo() {
    auto ui = std::make_shared<MemoryXOConsoleUI>();
    auto board = std::make_shared<MemoryXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_by_four() {
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four() {
    auto ui = std::make_shared<FourIARConsoleUI>();
    auto board = std::make_shared<FourIARBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Infinity() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word_xo() {
    auto ui = std::make_shared<Game4UI>();
    auto board = std::make_shared<Game4Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_five_by_five_xo() {
    auto ui = std::make_shared<Game3UI>();
    auto board = std::make_shared<Game3Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
                << "   FCAI Board Games Menu\n"
                << "==============================\n"
                << "1. Classic X-O (3x3)\n"
                << "2. SUS Tic-Tac-Toe\n"
                << "3. Four-in-a-row\n"
                << "4. 5 x 5 Tic-Tac-Toe\n"
                << "5. Word Tic-Tac-Toe\n"
                << "6. Misere Tic-Tac-Toe\n"
                << "7. Diamond Tic-Tac-Toe\n"
                << "8. 4 x 4 Tic-Tac-Toe\n"
                << "9. Pyramid Tic-Tac-Toe\n"
                << "10. Numerical Tic-Tac-Toe\n"
                << "11. Infinity Tic-Tac-Toe\n"
                << "12. Memory Tic-Tac-Toe\n"
                << "0. Exit\n"
                << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
            case 1:
                play_xo();
                break;
            case 2:
                play_sus();
                break;
            case 3:
                play_four();
                break;
            case 4:
                play_five_by_five_xo();
                break;
            case 5:
                play_word_xo();
                break;
            case 6:
                play_Misere();
                break;
            case 7:
                play_Diamond();
                break;
            case 8:
                play_four_by_four();
                break;
            case 9:
                play_pyramid();
                break;
            case 10:
                play_numerical();
                break;
            case 11:
                play_Infinity();
                break;
            case 12:
                play_memory_xo();
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
                break;
        }
    }
    return 0;
}

#ifndef INFINITY_GAME11_H
#define INFINITY_GAME11_H
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>


using namespace std;

class InfinityBoard : public bgf::Board<char>{
    public:
    InfinityBoard();

    bool update_board(const bgf::Move<char>& chosenMove) override;
    bool is_win(const bgf::Player<char>& playerTurn) const override;
    bool is_draw(const bgf::Player<char>& playerTurn) const override;
    
    vector<bgf::Move<char>> moves_history;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class InfinityConsoleUI : public bgf::ConsoleUI<char>{
public:
    InfinityConsoleUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& playerTurn) override;
};

#endif
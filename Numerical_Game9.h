#ifndef NUMERICAL_GAME9_H
#define NUMERICAL_GAME9_H
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;

class NumericalBoard : public bgf::Board<int>{
    public:
    NumericalBoard();
    bool update_board(const bgf::Move<int>& chosenMove) override;
    bool undo_move(const bgf::Move<int>& chosenMove) override;
    bool is_win(const bgf::Player<int>& playerTurn) const override;
    bool is_draw(const bgf::Player<int>& playerTurn) const override;

    vector<bgf::Move<int>> get_valid_moves(int playerNum) const override;
    unique_ptr<bgf::Board<int>> clone() const override;
};
class NumericalConsoleUI:public bgf::ConsoleUI<int>{
    public:
    NumericalConsoleUI();
    array<shared_ptr<bgf::Player<int>>,2> setup_players() override;
    optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& playerTurn) override;
};
#endif

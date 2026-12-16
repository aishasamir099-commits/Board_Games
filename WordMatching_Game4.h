#pragma once

#include "BoardGame_Framework.h"

class Game4Board : public bgf::Board<char> {
public:
    Game4Board();

    bool update_board(const bgf::Move<char> &move) override;

    bool undo_move(const bgf::Move<char> &move) override;

    bool is_win(const bgf::Player<char> &p) const override;

    bool is_draw(const bgf::Player<char> &p) const override;

    std::unique_ptr<bgf::Board<char> > clone() const override;

    std::vector<bgf::Move<char> > get_valid_moves(char sym) const override;
};

class Game4AIPlayer : public bgf::Player<char> {
public:
    Game4AIPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char> > choose_move() override;
};

class Game4UI : public bgf::ConsoleUI<char> {
public:
    std::array<std::shared_ptr<bgf::Player<char> >, 2> setup_players() override;

    std::optional<bgf::Move<char> > get_human_move(const bgf::Player<char> &player) override;
};

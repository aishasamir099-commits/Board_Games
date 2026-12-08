#pragma once

#include "XO_Game.h"
#include <array>
#include <memory>
#include <vector>

class MemoryXOBoard : public XOBoard {
public:
    MemoryXOBoard() = default;

    bool update_board(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
};

class MemoryXOConsoleUI : public XOConsoleUI {
public:
    MemoryXOConsoleUI() = default;

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};
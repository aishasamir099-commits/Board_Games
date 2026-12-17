#include "Memory_XO_Game.h"

namespace {
    constexpr char EMPTY = ' ';
    constexpr char FILLED = '#';
}

// ==================== MemoryXOBoard ====================

bool MemoryXOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (in_bounds(x, y) && board[x][y] != EMPTY) {
        return false;
    }
    return XOBoard::update_board(move);
}

std::unique_ptr<bgf::Board<char>> MemoryXOBoard::clone() const {
    return std::make_unique<MemoryXOBoard>(*this);
}

std::vector<std::vector<char>> MemoryXOBoard::get_display_matrix() const {
    bgf::Player<char> x("X", 'X', bgf::PlayerType::HUMAN);
    bgf::Player<char> o("O", 'O', bgf::PlayerType::HUMAN);

    if (is_win(x) || is_win(o) || n_moves == 9) {
        return board;
    }


    std::vector<std::vector<char>> hidden = board;
    for (auto& row : hidden)
        for (char& cell : row)
            if (cell != EMPTY)
                cell = FILLED;
    return hidden;
}

// ==================== MemoryXOConsoleUI ====================

std::array<std::shared_ptr<bgf::Player<char> >, 2> MemoryXOConsoleUI::setup_players() {
    auto create_player = [this](const std::string &label, char symbol)
        -> std::shared_ptr<bgf::Player<char> > {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char> >(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<XOMinimaxPlayer>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char> >(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

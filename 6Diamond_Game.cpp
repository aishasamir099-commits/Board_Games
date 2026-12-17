#include "6Diamond_Game.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <vector>

// ==================== DiamondBoard ====================

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, BLANK) {



    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (std::abs(i - 2) + std::abs(j - 2) > 2) { //used manhattan distance rule
                board[i][j] = BLOCKED; 
            }
        }
    }
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y)||board[x][y] ==BLOCKED||board[x][y]!= BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y)||board[x][y]==BLANK||board[x][y]== BLOCKED) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};

    struct Line { int dir, r, c; };
    std::vector<Line> threes, fours;

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (board[r][c] != s) continue;

            for (int d = 0; d < 4; ++d) {
                // 3-line
                bool ok3 = true;
                for (int k = 1; k < 3; ++k) {
                    int nr = r + dr[d] * k, nc = c + dc[d] * k;
                    if (!in_bounds(nr, nc) || board[nr][nc] != s) { ok3 = false; break; }
                }
                if (ok3) threes.push_back({d, r, c});

                // 4-line
                bool ok4 = true;
                for (int k = 1; k < 4; ++k) {
                    int nr = r + dr[d] * k, nc = c + dc[d] * k;
                    if (!in_bounds(nr, nc) || board[nr][nc] != s) { ok4 = false; break; }
                }
                if (ok4) fours.push_back({d, r, c});
            }
        }
    }

    for (const auto& t : threes) {
        for (const auto& f : fours) {
            if (t.dir == f.dir) continue; // diff directions

            bool share = false;
            for (int i = 0; i < 3 && !share; ++i) {
                int tr = t.r + dr[t.dir] * i, tc = t.c + dc[t.dir] * i;
                for (int j = 0; j < 4; ++j) {
                    int fr = f.r + dr[f.dir] * j, fc = f.c + dc[f.dir] * j;
                    if (tr == fr && tc == fc) { share = true; break; }
                }
            }
            if (share) return true;
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 13 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;



    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== DiamondMinimaxPlayer ====================

DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char DiamondMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== DiamondConsoleUI ====================

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
#include "WordMatching_Game4.h"

#include <fstream>
#include <string>
#include <unordered_set>
#include <algorithm>
#include <iostream>

namespace {
    constexpr char EMPTY = ' ';
}


Game4Board::Game4Board()
    : bgf::Board<char>(3, 3, EMPTY) {
}

bool Game4Board::update_board(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char raw = move.get_symbol();
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(raw)));

    if (!in_bounds(x, y) || board[x][y] != EMPTY) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool Game4Board::undo_move(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == EMPTY) {
        return false;
    }

    board[x][y] = EMPTY;
    --n_moves;
    return true;
}

static std::unordered_set<std::string> load_words(const std::string &path) {
    std::unordered_set<std::string> words;
    std::ifstream file(path);

    if (!file.is_open()) {
        std::cerr << "Could not open " << path << "\n";
        return words;
    }

    std::string w;
    while (file >> w) {
        std::transform(w.begin(), w.end(), w.begin(),
                       [](unsigned char c) { return std::toupper(c); });
        words.insert(w);
    }
    return words;
}

bool is_word(const std::string &word) {
    static const std::unordered_set<std::string> words = load_words("dic.txt");
    return words.find(word) != words.end(); 
}

bool Game4Board::is_win(const bgf::Player<char> &player) const {
    static constexpr int LINES[8][3][2] = {
        {{0, 0}, {0, 1}, {0, 2}},
        {{1, 0}, {1, 1}, {1, 2}},
        {{2, 0}, {2, 1}, {2, 2}},
        {{0, 0}, {1, 0}, {2, 0}},
        {{0, 1}, {1, 1}, {2, 1}},
        {{0, 2}, {1, 2}, {2, 2}},
        {{0, 0}, {1, 1}, {2, 2}},
        {{0, 2}, {1, 1}, {2, 0}}
    };

    for (const auto& line : LINES) {
        char a = board[ line[0][0] ][ line[0][1] ];
        char b = board[ line[1][0] ][ line[1][1] ];
        char c = board[ line[2][0] ][ line[2][1] ];
        std::string word = {a, b, c};
        std::string rev(word.rbegin(), word.rend());
        if (is_word(word) || is_word(rev)) {
            return true;
        }
    }
    return false;
}

bool Game4Board::is_draw(const bgf::Player<char> &player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> Game4Board::clone() const {
    return std::make_unique<Game4Board>(*this);
}

std::vector<bgf::Move<char>> Game4Board::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve((9 - n_moves)*26);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == EMPTY) {
                for (char letter = 'A'; letter <= 'Z'; ++letter) {
                    moves.emplace_back(i, j, letter);
                }
            }
        }
    }
    return moves;
}

Game4AIPlayer::Game4AIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char>> Game4AIPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim = board->clone();
    if (!sim) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    for (const auto& move : candidates) {
        sim->update_board(move);
        bool wins = sim->is_win(*this);
        sim->undo_move(move);
        if (wins) return move;
    }

    std::vector<bgf::Move<char>> safe_moves;
    for (const auto& move : candidates) {
        sim->update_board(move);

        bool opponent_can_win = false;
        for (const auto& reply : sim->get_valid_moves(this->symbol)) {
            sim->update_board(reply);
            bool wins = sim->is_win(*this);
            sim->undo_move(reply);
            if (wins) {
                opponent_can_win = true;
                break;
            }
        }

        sim->undo_move(move);
        if (!opponent_can_win) safe_moves.push_back(move);
    }

    const auto& pool = safe_moves.empty() ? candidates : safe_moves;
    static std::mt19937 rng{ std::random_device{}() };
    std::uniform_int_distribution<size_t> dist(0, pool.size() - 1);
    return pool[dist(rng)];
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Game4UI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<Game4AIPlayer>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

std::optional<bgf::Move<char>> Game4UI::get_human_move(const bgf::Player<char> &player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name() << " enter x y (0 to 2) then a letter: ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2
           || !std::isalpha(static_cast<unsigned char>(letter))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter x y (0 to 2) then a letter: ";
           }

    return bgf::Move<char>(x, y, letter);
}
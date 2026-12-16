#include "FiveByFiveXO_Game3.h"

namespace {
    constexpr char EMPTY = ' ';
}

Game3Board::Game3Board()
    : bgf::Board<char>(5, 5, EMPTY) {
}

bool Game3Board::update_board(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != EMPTY) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool Game3Board::undo_move(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == EMPTY) {
        return false;
    }

    board[x][y] = EMPTY;
    --n_moves;
    return true;
}

bool Game3Board::is_end() const {
    return n_moves == rows * columns - 1;
}

int count_sequences(const std::vector<std::vector<char> > &b, char sym) {
    int count = 0;

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (b[i][j] == sym && b[i][j + 1] == sym && b[i][j + 2] == sym)
                count++;
            if (b[j][i] == sym && b[j + 1][i] == sym && b[j + 2][i] == sym)
                count++;
        }
    }

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (b[i][j] == sym && b[i + 1][j + 1] == sym && b[i + 2][j + 2] == sym)
                count++;
        }
    }

    for (int i = 0; i < 3; ++i) {
        for (int j = 2; j < 5; ++j) {
            if (b[i][j] == sym && b[i + 1][j - 1] == sym && b[i + 2][j - 2] == sym)
                count++;
        }
    }

    return count;
}


bool Game3Board::is_win(const bgf::Player<char> &player) const {
    if (!is_end()) return false;

    char me = player.get_symbol();
    char other = (me == 'X') ? 'O' : 'X';

    return count_sequences(board, me) > count_sequences(board, other);
}

bool Game3Board::is_lose (const bgf::Player<char> &player) const {
    if (!is_end()) return false;

    char me = player.get_symbol();
    char other = (me == 'X') ? 'O' : 'X';

    return count_sequences(board, me) < count_sequences(board, other);
}

bool Game3Board::is_draw(const bgf::Player<char>& player) const {
    if (!is_end()) return false;

    char me = player.get_symbol();
    char other = (me == 'X') ? 'O' : 'X';

    return count_sequences(board, me) == count_sequences(board, other);
}

std::unique_ptr<bgf::Board<char>> Game3Board::clone() const {
    return std::make_unique<Game3Board>(*this);
}

std::vector<bgf::Move<char>> Game3Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == EMPTY) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

Game3AIPlayer::Game3AIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char>> Game3AIPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim = board->clone();
    if (!sim) return std::nullopt;

    char other = (symbol == 'X') ? 'O' : 'X';

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& mv : sim->get_valid_moves(symbol)) {
        sim->update_board(mv);
        const auto& m = sim->get_board_matrix();
        int score = count_sequences(m, symbol) - count_sequences(m, other);
        sim->undo_move(mv);

        if (score > best_score) {
            best_score = score;
            best_move = mv;
        }
    }
    return best_move;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Game3UI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<Game3AIPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> Game3UI::get_human_move(const bgf::Player<char>& player) {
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
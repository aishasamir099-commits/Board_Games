#include "Four_IAR.h"
#include <algorithm>
#include <iostream>
#include <limits>

FourIARBoard::FourIARBoard()
	: bgf::Board<char>(6, 7, ' ') {
}

bool FourIARBoard::update_board(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	char sym = move.get_symbol();

	if (!in_bounds(x, y) || board[x][y] != ' ') {
		return false;
	}

	board[x][y] = sym;
	++n_moves;
	return true;
}

bool  FourIARBoard::is_win(const bgf::Player<char>& player) const {
	char s = player.get_symbol();
	for (int i = 0; i < 6; ++i){ //check the rows
		for (int j = 0; j < 4;++j) {
			if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s && board[i][j + 3]==s) {
				return true;
			}
		}
	}
	for (int j = 0; j < 7; ++j) { //check coloumns
		for(int i=0; i<3;++i)
		if (board[i][j] == s && board[i+1][j] == s && board[i+2][j] == s && board[i+3][j]==s) {
			return true;
		}
	}
	for (int i = 0; i < 3;++i) { //check diagonals left to right
		for (int j = 0; j < 4;++j) {
			if (i == 3 && j == 0) continue;
			if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j+2] == s && board[i + 3][j + 3]==s) {
				return true;
			}

		}
	}
	for (int i = 0; i < 3;++i) { //check diagonals left to right
		for (int j = 6; j >= 4;--j) {
			if (i == 3 && j == 6) continue;
			if (board[i][j] == s && board[i + 1][j - 1] == s && board[i + 2][j-2] == s && board[i + 3][j - 3]== s) {
				return true;
			}

		}
	}
	return false;

}

bool  FourIARBoard::is_draw(const bgf::Player<char>& player) const {
	return n_moves == 42 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>>  FourIARBoard::clone() const {
	return std::make_unique< FourIARBoard>(*this);
}

std::vector<bgf::Move<char>>  FourIARBoard::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> moves;
	moves.reserve(42 - n_moves);

	for (int i = 0; i < rows; ++i) {
		for (int j = 0; j < columns; ++j) {
			if (board[i][j] == ' ') {
				moves.emplace_back(i, j, symbol);
			}
		}
	}
	return moves;
}

FOURAI::FOURAI(std::string name, char symbol)
	: bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FOURAI::opponent_symbol() const {
	return (this->symbol == 'X') ? 'O' : 'X';
}

int FOURAI::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
	bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
	bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

	if (sim_board.is_win(self_probe)) return 43 - depth;
	if (sim_board.is_win(opp_probe)) return depth - 43;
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

std::optional<bgf::Move<char>> FOURAI::choose_move() {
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

FourIARConsoleUI::FourIARConsoleUI()
	: bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourIARConsoleUI::setup_players() {
	auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
		std::string name = prompt_player_name(label);
		bgf::PlayerType type = prompt_player_type(label);

		switch (type) {
		case bgf::PlayerType::RANDOM:
			return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
		case bgf::PlayerType::AI:
			return std::make_shared<FOURAI>(name, symbol);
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
std::optional<bgf::Move<char>> FourIARConsoleUI::get_human_move(const bgf::Player<char>& player) {
	int x, y;
	std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
		<< "), enter x (0 to 5) and y (0 to 6): ";

	while (!(std::cin >> x >> y) || x < 0 || x > 5 || y < 0 || y > 6) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
	}

	return bgf::Move<char>(x, y, player.get_symbol());
}
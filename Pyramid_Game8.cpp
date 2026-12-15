#include "Pyramid_Game8.h"
#include <iostream>
#include <limits>

using namespace std;


const char BLANK=' ';
PyramidBoard::PyramidBoard():bgf::Board<char>(3,5,BLANK){
}

bool PyramidBoard::update_board(const bgf::Move<char>& chosenMove){
    int row= chosenMove.get_x();
    int column=chosenMove.get_y();
    char symb=chosenMove.get_symbol();

    if (!in_bounds(row, column) || board[row][column]!=BLANK) {
        return false;
    }
    if((row==0 && column!=2 )|| (row==1 && (column<1 || column>3))){
        return false;
    }
    board[row][column]=symb;
    ++n_moves;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& chosenMove){
    int row=chosenMove.get_x();
    int column=chosenMove.get_y();

    if(!in_bounds(row, column) || board[row][column]==BLANK){
        return false;
    }

    board[row][column]=BLANK;
    --n_moves;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& playerTurn) const{
    char symb=playerTurn.get_symbol();
    // 2 diagonals
    if((board[2][0]==symb && board[1][1]==symb && board[0][2]==symb)|| (board[0][2]==symb && board[1][3]==symb && board[2][4]==symb)){
        return true;
    }
    //vert
    if(board[0][2]==symb && board[1][2]==symb && board[2][2]==symb){
        return true;
    }
    //horiz
    if((board[1][1]==symb && board[1][2]==symb && board[1][3]==symb)||(board[2][0]==symb && board[2][1]==symb && board[2][2]==symb)||(board[2][1]==symb && board[2][2]==symb && board[2][3]==symb)||(board[2][2]==symb && board[2][3]==symb && board[2][4]==symb)){
        return true;
    }
    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& playerTurn) const{
    return n_moves == 9 && !is_win(playerTurn);
}

unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>>moves;
    moves.reserve(9 - n_moves);

    for(int i=0;i<3;i++){
        for(int j=0;j<5;j++){
            // skips positions not included in pyramid
            if((i==0 && j!=2 )|| (i==1 && (j<1 || j>3))){
                continue;
            }
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }

        }
    }
    return moves;
}

//smart ai
PyramidAI::PyramidAI(string name, char symbol):bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

char PyramidAI::opponent_symbol() const{
    if(this->symbol=='X'){
        return 'O';
    }
    else{
        return 'X';
    }
}

int PyramidAI::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const{
    bgf::Player<char> aiPlayer(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> oppPlayer("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    //ai won?
    if (sim_board.is_win(aiPlayer)){
        return 10 - depth;
    }
    // opp won?
    if (sim_board.is_win(oppPlayer)){
        return depth - 10;
    } 
    if (sim_board.is_draw(aiPlayer)){
        return 0;
    }

    if(is_maximizing){
        int bestScore =numeric_limits<int>::min();
        vector<bgf::Move<char>>ai_moves= sim_board.get_valid_moves(this->symbol);

        for(int i=0; i< ai_moves.size(); i++){
            bgf::Move<char> chosenMove= ai_moves[i];
            sim_board.update_board(chosenMove);
            int score= minimax(sim_board, depth+1, false);
            if(score>bestScore){
                bestScore=score;
            }
            sim_board.undo_move(chosenMove);
        }
        return bestScore;
    } 
    else{
        int bestScore=numeric_limits<int>::max();
        vector<bgf::Move<char>> opp_moves= sim_board.get_valid_moves(opponent_symbol());
        for(int i=0; i< opp_moves.size(); i++){
            bgf::Move<char> chosenMove= opp_moves[i];
            sim_board.update_board(chosenMove);
            int score= minimax(sim_board, depth+1, true);
            if(score<bestScore){
                bestScore=score;
            }
            sim_board.undo_move(chosenMove);
        }
        return bestScore;
    }
}

optional<bgf::Move<char>>PyramidAI::choose_move(){
    const bgf::Board<char>* board= this->get_board_ptr();
    if(board==nullptr){
        return nullopt;
    }
    unique_ptr<bgf::Board<char>> copy_board=board->clone();
    if(copy_board==nullptr){
        return nullopt;
    }
    vector<bgf::Move<char>>ai_moves= copy_board->get_valid_moves(this->symbol);
    if(ai_moves.empty()){
        return nullopt;
    }
    int bestScore =numeric_limits<int>::min();
    optional<bgf::Move<char>>bestMove= nullopt;
    for(int i=0; i< ai_moves.size(); i++){
            bgf::Move<char> chosenMove= ai_moves[i];
            copy_board->update_board(chosenMove);
            int score = minimax(*copy_board, 0, false);
            copy_board->undo_move(chosenMove);
            if(score>bestScore){
                bestScore=score;
                bestMove=chosenMove;
            }
        }
        return bestMove;
    }
    
    PyramidConsoleUI::PyramidConsoleUI():bgf::ConsoleUI<char>(3){

    }
   
    array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players(){
    string name1= prompt_player_name("Player X");
    bgf::PlayerType type1= prompt_player_type("Player X");
    string name2= prompt_player_name("Player O");
    bgf::PlayerType type2= prompt_player_type("Player O");

    shared_ptr<bgf::Player<char>> player1;
    shared_ptr<bgf::Player<char>> player2;
    if(type1== bgf::PlayerType::HUMAN){
        player1= make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);
    }
    else if(type1==bgf::PlayerType::RANDOM){
        player1= make_shared<bgf::RandomPlayer<char>>(name1, 'X');
    }
    else if(type1==bgf::PlayerType::AI){
        player1= make_shared<PyramidAI>(name1, 'X');
    }
    
    if(type2== bgf::PlayerType::HUMAN){
        player2= make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);
    }
    else if(type2==bgf::PlayerType::RANDOM){
        player2= make_shared<bgf::RandomPlayer<char>>(name2, 'O');
    }
    else if(type2==bgf::PlayerType::AI){
        player2= make_shared<PyramidAI>(name2,'O');
    }
    return {player1, player2};
}
void PyramidConsoleUI::display_board_matrix(const vector<vector<char>>& matrix) const{
    cout<<"           0    1    2    3    4"<<endl
        <<"  0                 ["<<matrix[0][2]<<"]"<<endl
        <<"  1              ["<<matrix[1][1]<<"]["<<matrix[1][2]<<"]["<<matrix[1][3]<<"]"<<endl
        <<"  2           ["<<matrix[2][0]<<"]["<<matrix[2][1]<<"]["<<matrix[2][2]<<"]["<<matrix[2][3]<<"]["<<matrix[2][4]<<"]"<<endl;
}

optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& playerTurn){
    int row,column;
    cout<<playerTurn.get_name()<< "'s turn ("<<playerTurn.get_symbol()<<")"<<endl;
    cout<< "Enter the row and column of the cell you want to place your token in (row 0-2 , column 0-4): ";
    cin>>row>>column;

     return bgf::Move<char>(row, column, playerTurn.get_symbol());
}


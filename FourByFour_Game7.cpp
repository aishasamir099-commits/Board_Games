#include "FourByFour_Game7.h"
#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>

using namespace std;

const char BLANK=' ';
FourByFourBoard::FourByFourBoard():bgf::Board<char>(4,4,BLANK){
    board[0][0]='O';
    board[0][1]='X';
    board[0][2]='O';
    board[0][3]='X';

    board[3][0]='X';
    board[3][1]='O';
    board[3][2]='X';
    board[3][3]='O';
}

bool FourByFourBoard::update_board(const bgf:: Move<char>& chosenMove){
    int row= chosenMove.get_x();
    int column= chosenMove.get_y();
    char symb= chosenMove.get_symbol();

    if(!chosenMove.has_origin()){
        return false;
    }
    int from_row= chosenMove.get_from_x().value();
    int from_column= chosenMove.get_from_y().value();

    if(row<0 || row>=4 || column<0 || column>=4|| from_row<0 
        || from_row>=4 || from_column<0 || from_column>=4){
        return false;
    }
    if(board[from_row][from_column]!=symb || board[row][column]!=BLANK){
        return false;
    }

    // check horiz move and vert move
    bool horiz= (row==from_row && (column==from_column+1 || column==from_column-1));
    bool vert= (column==from_column && (row==from_row+1 || row==from_row-1));
    if(!horiz && !vert){
        return false;
    }

    // move token to the new chosen move + empty old cell
    board[row][column]= symb;
    board[from_row][from_column]= BLANK;

    ++n_moves;
    return true;
}

bool FourByFourBoard::undo_move(const bgf::Move<char>& chosenMove){
    int row = chosenMove.get_x();
    int column = chosenMove.get_y();
    char symb = chosenMove.get_symbol();

    if(!chosenMove.has_origin()){
        return false;
    }
    int from_row= chosenMove.get_from_x().value();
    int from_column= chosenMove.get_from_y().value();
    
    if(row<0 || row>=4 || column<0 || column>=4|| from_row<0 
        || from_row>=4 || from_column<0 || from_column>=4){
        return false;
    }

    if (board[row][column]!=symb || board[from_row][from_column]!=BLANK){
        return false;
    }

    board[from_row][from_column]=symb;
    board[row][column]=BLANK;
    --n_moves;
    return true;

}

bool FourByFourBoard::is_win(const bgf::Player<char>& playerTurn) const{
    char symb=playerTurn.get_symbol();

    for (int i=0; i<4;i++){
       // horiz
       if ((board[i][0]==symb && board[i][1]==symb && board[i][2]==symb) || (board[i][1]==symb && board[i][2]==symb && board[i][3]==symb)){
            return true;
       }
         // vert
         if((board[0][i]==symb && board[1][i]==symb && board[2][i]==symb) || (board[1][i]==symb && board[2][i]==symb && board[3][i]==symb)){
            return true;
        }
    }
     // diagonal top left to bottom right
        if((board[0][0]==symb && board[1][1]==symb && board[2][2]==symb) || (board[1][1]==symb && board[2][2]==symb && board[3][3]==symb) ||( board[1][0]==symb && board[2][1]==symb && board[3][2]==symb) || (board[0][1]==symb && board[1][2]==symb && board[2][3]==symb)){
            return true;
        }
        // diagonal top right to bottom left
        if((board[0][3]==symb && board[1][2]==symb && board[2][1]==symb) || (board[1][2]==symb && board[2][1]==symb && board[3][0]==symb)|| (board[0][2]==symb && board[1][1]==symb && board[2][0]==symb) || (board[1][3]==symb && board[2][2]==symb && board[3][1]==symb)){
            return true;
        }
    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& playerTurn) const{
   char opp_symbol;
    if(playerTurn.get_symbol()=='X'){
        opp_symbol='O';
    }
    else{
        opp_symbol='X';
    }
    vector<bgf::Move<char>> valid_moves= get_valid_moves(opp_symbol);
    return valid_moves.empty();
}

unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const{
    return make_unique<FourByFourBoard>(*this);
}

vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const{
    vector<bgf::Move<char>>moves;
    for(int i=0; i<4; i++){
        for(int j=0; j<4; j++){
            if(board[i][j]==symbol){
                //up
                if(i>0 && board[i-1][j]==BLANK){
                    moves.emplace_back(i-1,j,symbol,i,j);
                }
                //down
                if(i<3 && board[i+1][j]==BLANK){
                    moves.emplace_back(i+1,j,symbol,i,j);
                }
                //right
                if(j<3 && board[i][j+1]==BLANK){
                    moves.emplace_back(i,j+1,symbol,i,j);
                }
                //left
                if(j>0 && board[i][j-1]==BLANK){
                    moves.emplace_back(i,j-1,symbol,i,j);
                }
            }
        }
    }
    return moves;
}
// smart ai
FourByFourAI::FourByFourAI(string playerName, char symbol): bgf::Player<char>(playerName, symbol,bgf::PlayerType::AI){

}
char FourByFourAI::opponent_symbol() const{
    if(this->symbol=='X'){
        return 'O';
    }
    else{
        return 'X';
    }
}
int FourByFourAI::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const{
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

    if (sim_board.is_draw(aiPlayer) || sim_board.is_draw(oppPlayer)){
        return 0;
    }

    if(depth>=5){
        return 0;
    }

    if (is_maximizing){
        int bestScore =numeric_limits<int>::min();
        vector<bgf::Move<char>> /*possible ai moves*/ ai_moves= sim_board.get_valid_moves(this->symbol);
        for(int i=0; i< ai_moves.size(); i++){
            bgf::Move<char> chosenMove= ai_moves[i];
            // try move on board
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
optional<bgf::Move<char>>FourByFourAI::choose_move(){
    /*gets current board*/ const bgf::Board<char>* board= this->get_board_ptr();
    if(board==nullptr){
        return nullopt;
    }
    /*copies current board after getting it*/ unique_ptr<bgf::Board<char>> copy_board=board->clone();
    if(copy_board==nullptr){
        return nullopt;
    }
    // get all possible ai moves
    vector<bgf::Move<char>>ai_moves= copy_board->get_valid_moves(this->symbol);
    if(ai_moves.empty()){
        return nullopt;
    }
    int bestScore =numeric_limits<int>::min();
    optional<bgf::Move<char>>bestMove= nullopt;
    for(int i=0; i< ai_moves.size(); i++){
            bgf::Move<char> chosenMove= ai_moves[i];
            // try move on copyied board
            copy_board->update_board(chosenMove);
            int score= minimax(*copy_board, 0, false);
            copy_board->undo_move(chosenMove);
            if(score>=bestScore){
                bestScore=score;
                bestMove=chosenMove;
            }
        }
        return bestMove;
}

FourByFourConsoleUI::FourByFourConsoleUI():bgf::ConsoleUI<char>(4){
}
array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players(){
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
        player1= make_shared<FourByFourAI>(name1, 'X');
    }
    
    if(type2== bgf::PlayerType::HUMAN){
        player2= make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);
    }
    else if(type2==bgf::PlayerType::RANDOM){
        player2= make_shared<bgf::RandomPlayer<char>>(name2, 'O');
    }
    else if(type2==bgf::PlayerType::AI){
        player2= make_shared<FourByFourAI>(name2, 'O');
    }
    return {player1, player2};
}

optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& playerTurn){
    int from_row, to_row, from_column, to_column;
    cout<<playerTurn.get_name()<< "'s turn ("<<playerTurn.get_symbol()<<")"<<endl;
    cout<< "Enter the row and column (between 0 and 3) of the token you want to move: ";
    cin>>from_row>>from_column;
    while(from_row<0 || from_row>3 || from_column<0 || from_column>3){
        cout<<"Invalid position. Enter row and column between 0 and 3: ";
        cin>>from_row>>from_column;
    }
    cout<<"Enter row and column you want to move the token to: ";
    cin>>to_row>>to_column;
    while(to_row<0 || to_row>3 || to_column<0 || to_column>3){
        cout<<"Invalid move!! Enter row and column between 0 and 3: ";
        cin>>to_row>>to_column;
    }
    return bgf::Move<char>(to_row, to_column, playerTurn.get_symbol(), from_row,from_column);
}



    

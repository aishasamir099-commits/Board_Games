#include "Infinity_Game11.h"
#include <iostream>

using namespace std;


const char BLANK=' ';
InfinityBoard::InfinityBoard():bgf::Board<char>(3, 3, BLANK){

}

bool InfinityBoard::update_board(const bgf:: Move<char>& chosenMove){
    int row= chosenMove.get_x();
    int column= chosenMove.get_y();
    char symb= chosenMove.get_symbol();

    if(!in_bounds(row, column)||board[row][column]!= BLANK){
        return false;
    }
    
    board[row][column]=symb;
    moves_history.emplace_back(chosenMove); //save in moves history to know which symbol is the oldest
    ++n_moves;
    // check if player has 3 marks in a row before removing
    if (is_win(bgf::Player<char>("Player",symb, bgf::PlayerType::HUMAN))){
        return true;
    }
    if (moves_history.size()>6){
        int oldest_row= moves_history[0].get_x();
        int oldest_col= moves_history[0].get_y();

        board[oldest_row][oldest_col]= BLANK;
        moves_history.erase(moves_history.begin());
    }
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& playerTurn) const{
    char sym= playerTurn.get_symbol();

    for(int i=0; i<3; i++){
        if((board[i][0] ==sym && board[i][1]==sym && board[i][2] == sym)||(board[0][i] == sym && board[1][i] == sym && board[2][i] == sym) ) {
            return true; // check rows or columns
        }
    }
    if((board[0][0]== sym && board[1][1] == sym && board[2][2] == sym)||(board[0][2] == sym && board[1][1] == sym && board[2][0] == sym)) {
        return true; // check the two diagonals
    }
    return false;
}

bool InfinityBoard::is_draw(const bgf::Player<char>& playerTurn) const{
   return false;
}

vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i <3; i++) {
        for (int j=0; j <3; j++) {
            if (board[i][j]== BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;

}

InfinityConsoleUI::InfinityConsoleUI(): bgf::ConsoleUI<char>(3){
}

array<shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players(){
    string name1= prompt_player_name("Player X");
    string type1;
    cout<<"Choose player X type:"<<endl<<"1. Human"<<endl<<"2. Random Computer"<<endl;
    cin>>type1;
        
    string name2= prompt_player_name("Player O");
    string type2;
    cout<<"Choose player O type:"<<endl<<"1. Human"<<endl<<"2. Random Computer"<<endl;
    cin>>type2;

    while(type1!="1" && type1!="2"){
        cout<<"Invalid type1 choice. Enter 1 or 2: ";
        cin>>type1;
    }
    while(type2!="1" && type2!="2"){
        cout<<"Invalid type2 choice. Enter 1 or 2: ";
        cin>>type2; 
    }
    shared_ptr<bgf::Player<char>> player1;
    shared_ptr<bgf::Player<char>> player2;

    if(type1=="1"){
        player1 = make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);
    }
    else if(type1=="2"){
        player1= make_shared<bgf::RandomPlayer<char>>(name1, 'X');
    }
    
    if(type2=="1"){
        player2= make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);
    }
    else if(type2=="2"){
        player2= make_shared<bgf::RandomPlayer<char>>(name2, 'O');
    }
    return {player1, player2};
}

optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& playerTurn){
    int row,column;
    cout<<playerTurn.get_name()<< "'s turn ("<<playerTurn.get_symbol()<<")"<<endl;
    cout << "Enter the row and column between 0 and 2: ";
    cin>>row>>column;
    while(row<0|| row>=3|| column<0 || column>=3){
        cout<< "Invalid move!! Enter the row and column between 0 and 2: ";
        cin>>row>>column;
    }

    return bgf::Move<char>(row, column, playerTurn.get_symbol());

}



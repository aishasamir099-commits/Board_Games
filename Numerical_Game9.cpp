#include "Numerical_Game9.h"
#include <iostream>
#include <string>

using namespace std;

NumericalBoard::NumericalBoard()
:bgf::Board<int>(3, 3, 0) {
}

bool NumericalBoard::update_board(const bgf::Move<int>& chosenMove) {
    int rows = chosenMove.get_x();
    int columns = chosenMove.get_y();
    int num = chosenMove.get_symbol();

    if (!in_bounds(rows, columns) || board[rows][columns] != 0) {
        return false;
    }

    if(num<1 || num>9){
        return false;
    }
    // player 1 ( n moves %2 ==0 ) must use odd numbers
    if(num%2==0 && n_moves%2==0){
        return false;
    }
    // player 2 ( n moves %2 ==1 ) must use even numbers
    if(num%2!=0 && n_moves%2==1){
        return false;
    }
    // if num already used
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(board[i][j]==num){
                return false;
            }
        }
    }

    board[rows][columns] = num;
    ++n_moves;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& chosenMove) {
    int rows = chosenMove.get_x();
    int columns = chosenMove.get_y();
    int num= chosenMove.get_symbol();

    if (!in_bounds(rows, columns) || board[rows][columns] !=num) {
        return false;
    }
    board[rows][columns]=0;
    --n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& playerTurn) const {
    for (int i = 0; i < 3; ++i) {
        if((board[i][0] !=0 && board[i][1] !=0 && board[i][2] !=0) && (board[i][0] + board[i][1] + board[i][2] == 15) || 
            (board[0][i] !=0 && board[1][i] !=0 && board[2][i] !=0) && (board[0][i] + board[1][i] + board[2][i]== 15) ) {
            return true; // check rows or columns
        }
    }
    if((board[0][0] !=0 && board[1][1] !=0 && board[2][2] !=0) && (board[0][0] + board[1][1] + board[2][2] == 15)|| 
        (board[0][2] !=0 && board[1][1] !=0 && board[2][0] !=0) && (board[0][2] + board[1][1] + board[2][0]==15)) {
            return true; // check the two diagonals
        }
        
        return false;
}
bool NumericalBoard::is_draw(const bgf::Player<int>& playerTurn) const {
    return n_moves == 9 && !is_win(playerTurn);
}

unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return make_unique<NumericalBoard>(*this);
}

vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int playerNum) const {
    vector<bgf::Move<int>>moves;
    moves.reserve(9 - n_moves); // prepares memory for possible moves
    vector<int>numbers;

    if(playerNum==1){
        numbers={1,3,5,7,9};
        for(int i=0;i<5;i++){
            int num= numbers[i];
            bool usedNum= false;

            if(board[0][0]==num || board[0][1]==num || board[0][2]==num || board[1][0]==num || board[1][1]==num || board[1][2]==num || board[2][0]==num || board[2][1]==num || board[2][2]==num){
                usedNum= true;
            }
           if(!usedNum){
            for(int rows=0;rows<3;rows++){
                for(int columns=0;columns<3;columns++){
                    
                    if(board[rows][columns]==0){
                        moves.emplace_back(rows, columns, num);
                    }
                }
            }
        }
    }
}
else if(playerNum==2){
    numbers={2,4,6,8};
    
    for(int i=0;i<4;i++){
        int num= numbers[i];
        bool usedNum= false;
        if(board[0][0]==num || board[0][1]==num || board[0][2]==num || board[1][0]==num || board[1][1]==num || board[1][2]==num || board[2][0]==num || board[2][1]==num || board[2][2]==num){
            usedNum= true;
        }
        if(!usedNum){
            for(int rows=0;rows<3;rows++){
                for(int columns=0;columns<3;columns++){
                    
                    if(board[rows][columns]==0){
                        moves.emplace_back(rows, columns, num);
                    }
                }
            }
        }
    }
}
return moves;
}


NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3){
}
array<shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
        string name1= prompt_player_name("Player 1 (Odd)");
        string type1;
        cout<<"Choose Player 1 (Odd) type: "<<endl<<"1. Human"<<endl<<"2. Random Computer"<<endl;
        cin>>type1;
        
        string name2= prompt_player_name("Player 2 (Even)");
        string type2;
        cout<<"Choose Player 2 (Even) type: "<<endl<<"1. Human"<<endl<<"2. Random Computer"<<endl;
        cin>>type2;

        while(type1!="1" && type1!="2"){
            cout<<"Invalid type1 choice. Enter 1 or 2: ";
            cin>>type1;
        }
        while(type2!="1" && type2!="2"){
            cout<<"Invalid type2 choice. Enter 1 or 2: ";
            cin>>type2; 
        }
        shared_ptr<bgf::Player<int>> player1;
        shared_ptr<bgf::Player<int>> player2;

        if(type1=="1"){
            player1= make_shared<bgf::Player<int>>(name1, 1, bgf::PlayerType::HUMAN);
        }
        else if(type1=="2"){
            player1= make_shared<bgf::RandomPlayer<int>>(name1, 1);
        }
    
        if(type2=="1"){
            player2= make_shared<bgf::Player<int>>(name2, 2, bgf::PlayerType::HUMAN);
        }
        else if(type2=="2"){
            player2= make_shared<bgf::RandomPlayer<int>>(name2, 2);
        }
        return {player1, player2};
    }

    optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& playerTurn){
        int playerNum= playerTurn.get_symbol();
        int rows, columns, num;
        cout<<playerTurn.get_name()<< "'s turn"<<endl;
        if(playerNum==1){
            cout<<" Player 1 (Odd) enter row, column and an odd number from 1 to 9: ";
            cin>>rows>>columns>>num;
        }
        else if(playerNum==2){
            cout<<" Player 2 (Even) enter row, column and an even number from 2 to 8: ";
            cin>>rows>>columns>>num;
        }
        while(rows<0 || rows>2 || columns<0 || columns>2){
            cout<<"Invalid move!! Please enter row and column between 0 and 2: ";
            cin>>rows>>columns;
        }

        while(playerNum==1 && (num<1 || num>9 || num%2==0)){
            cout<<" Player 1 must enter an odd number from 1 to 9: ";
            cin>>num;
        }

        while(playerNum==2 && (num<2 || num>8 || num%2!=0)){
            cout<<" Player 2 must enter an even number from 2 to 8: ";
            cin>>num;
        }
        
        return bgf::Move<int>(rows, columns, num);
    }
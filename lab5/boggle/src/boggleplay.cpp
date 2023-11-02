// You will edit and turn in this CPP file.
// Also remove these comments here and add your own.
// TODO: remove this comment header and replace with your own

#include <cstdlib>
#include <iostream>
#include <iomanip>
#include <sstream>
#include "Boggle.h"
#include "bogglemain.h"
#include "strlib.h"


// TODO: include any other header files you need

const string letters= "abcdefghijklmnobqrstuvwxyz";
/*
 * Plays one game of Boggle using the given boggle game state object.
 */
void playOneGame(Boggle& boggle) {
    // TODO: implement this function (and add any other functions you like to help you)

int boardWholeSize = boggle.boardOfLetters().size();
string board;

bool myBool = false;

while(!myBool){

    if (!yesOrNo("Do you want to generate a random board? (y/n)")){

        cout <<"To create the board, please input a string of 16 letters, repressenting the board from left to right, top to bottom. "<< endl;
        myBool = true;
        cin >> board;
        for (char c :board) {
            if(letters.find(c)>25){
                cout << "Only letters allowed!" << endl;
                myBool = false;
            }
        }
        if(board.size()!=16){
            cout << "The board should be exaxtly 16 letters, try with another configuration! " << endl;
            myBool = false;
        }
    }else{
        myBool = true;
        board = boggle.boardOfLetters();
    }
}

clearConsole();
cout << "It's your turn! "<<endl;

for(int i=0;i < boardWholeSize;i++){
    cout << board[i];
    if ((i+1) % boggle.BOARD_SIZE == 0)cout<<endl;

}




}

/*
 * Erases all currently visible text from the output console.
 */
void clearConsole() {
#if defined(_WIN32) || defined(_WIN64)
    std::system("CLS");
#else
    // assume POSIX
    std::system("clear");
#endif
}


void restart(Boggle ){
    boggle.
}





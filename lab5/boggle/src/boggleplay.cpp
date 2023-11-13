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

#include "lexicon.h"
#include <unordered_set>


// TODO: include any other header files you need


//static string board;


const string letters= "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
/*
 * Plays one game of Boggle using the given boggle game state object.
 */
void playOneGame(Boggle& boggle) {
    // TODO: implement this function (and add any other functions you like to help you)

    boardWriting(boggle);
    boggle.addToLex();
    chooseWord(boggle);

}


void boardWriting(Boggle& boggle){

    bool myBool = false;
    string board;
    Grid<char> boardGrid;

    while(!myBool){
        if (!yesOrNo("Do you want to generate a random board? (y/n)")){
            cout <<"To create the board, please input a string of 16 capital letters, repressenting the board from left to right, top to bottom. "<< endl;
            myBool = true;
            cin >> board;
            for (char c :board) {
                if(letters.find(c)>25){
                    myBool = false;
                }
            }
            if(myBool == false)cout << "Only letters allowed!" << endl;

            else if(board.size()!=16){
                cout << "The board should be exaxtly 16 letters, try with another configuration! " << endl;
                myBool = false;
            }else{
                boardGrid=boggle.boardToGrid(board);
            }
        }else{
           myBool = true;
           board = "FYCLIOMGORILHJHU";

                   //board ="ABDDRCSIIMINSETA";
                   //board="ABCDEFGHIJKLMNOP";
           boardGrid=boggle.boardToGrid(board);
           //boardGrid = boggle.boardOfLetters();
        }
    }
    clearConsole();
    cout << "It's your turn! "<<endl;
    boardPrinting(boggle);
}

void boardPrinting(Boggle boggle){

    stringstream board;
    for(int i=0;i < boggle.BOARD_SIZE;i++){
        for (int j=0; j < boggle.BOARD_SIZE; j++){
            board<< boggle.boardGrid[i][j];
        }
        board <<"\n";
    }
    cout << board.str();
}

void chooseWord(Boggle boggle){


    string word = "";

    int playerScore = 0;

    while(true){
        cout << "Type a word (or press Enter to end your turn): ";
        getline(cin, word);

        if(word.empty())break;
        int minWordLenght = boggle.MIN_WORD_LENGTH;
        int lettersInWord = word.size();



        int wordsQuantity = boggle.playerWords.size();
        bool checkForUsedWords = false;

        for(int i =0; i < wordsQuantity ; i++){
            if(boggle.playerWords.contains(word)){
                checkForUsedWords = true;
            }
        }

        if(checkForUsedWords){
             cout << "The word is already used! " << endl;
             boardPrinting(boggle);
        }else if(lettersInWord < minWordLenght){
            cout << "The word must contain at least 4 letters! " << endl;
            boardPrinting(boggle);
        }else if(!Lexicon(boggle.DICTIONARY_FILE).contains(word)){
            cout << "The word must be an english word! " << endl;
            boardPrinting(boggle);
        }else if(!boggle.isWordOnBoard(word)){
            cout << "That word can't be formed on this board." << endl;
        }else{
            boggle.playerWords.add(word);
            boardPrinting(boggle);
            playerScore += lettersInWord - 3;
            cout << "Your words ("<< boggle.playerWords.size() <<"): " << boggle.playerWords.toString() << endl;
            cout << "Your score: ("<< playerScore <<")" << endl;
        }
    }
    cout << "It's my turn!" << endl;
    boggle.findWord();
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








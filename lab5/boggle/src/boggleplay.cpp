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



    boggle.addToLex();
    //cout <<"Done" << endl;


    boardWriting(boggle);


   //boggle.boardChecking();


    chooseWord(boggle);


    cout << "123" << endl;
}


void boardWriting(Boggle& boggle){

    bool myBool = false;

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
            }
        }else{

           myBool = true;
           board = boggle.boardOfLetters();
        }
    }

    clearConsole();
    cout << "It's your turn! "<<endl;
    boardPrinting(boggle);





}



void boardPrinting(Boggle boggle){
    int boardWholeSize = boggle.BOARD_SIZE * boggle.BOARD_SIZE;


    for(int i=0;i < boardWholeSize;i++){
        cout << board[i];
        if ((i+1) % boggle.BOARD_SIZE == 0)cout<<endl;

    }

}


void chooseWord(Boggle boggle){


    vector<string> playersWords;
    string word = "";


    while(true){

        cout << "Type a word (or press Enter to end your turn): ";

        getline(cin, word);

        int minWordLenght = boggle.MIN_WORD_LENGTH;
        int lettersInWord = word.size();

        int wordsQuantity = playersWords.size();
        bool checkForUsedWords = false;

        for(int i =0; i < wordsQuantity ; i++){
            if(playersWords[i] == word){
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
            playersWords.push_back(word);
            boardPrinting(boggle);

            cout << "Your words ("<< playersWords.size() <<"): {" << playersWords.front()<<"}" << endl;

        }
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








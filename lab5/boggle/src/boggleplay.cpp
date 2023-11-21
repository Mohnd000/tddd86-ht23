/*
 * boggleplay prints out introductory message about the game and
 * then starts a loop that makes repeated calls to a function playOneGame.
*/

//albal207
//mohal172

#include <cstdlib>
#include <iostream>
#include <iomanip>
#include <sstream>
#include "Boggle.h"
#include "bogglemain.h"
#include "strlib.h"
#include "lexicon.h"
#include <unordered_set>

const string letters= "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
/*
 * Plays one game of Boggle using the given boggle game state object.
 */
void playOneGame(Boggle& boggle) {

    boardWriting(boggle);
    boggle.addToLex();
    chooseWord(boggle);
}

/*
 * boardWriting asks if the player wants to make his own board, otherwise the computer creates it.
 */
void boardWriting(Boggle& boggle){

    bool myBool = false;
    string inputBoard;
    Grid<char> boardGrid;
    if (!yesOrNo("Do you want to generate a random board? (y/n)")){

        // Iterate throght the game menu.
        while(!myBool){
            cout <<"Type the 16 letters to appear on the board: ";
            myBool = true;
            getline(cin, inputBoard);
            string board = toUpperCase(inputBoard);

            for (char c :board) {
                if(letters.find(c)>25){
                    myBool = false;
                }
            }
            if(myBool == false)cout << "That is not a valid 16-letter board String. Try again." << endl;

            else if(board.size()!=16){
                cout << "That is not a valid 16-letter board String. Try again. " << endl;
                myBool = false;
            }else{
                boardGrid=boggle.boardToGrid(board);
            }
        }
    }
    else{
               myBool = true;
               boardGrid = boggle.boardOfLetters();
            }
    clearConsole();
    cout << "It's your turn! "<<endl;
    boardPrinting(boggle);
}

/*
 * boardPrinting changes board to a string and prints out for the player.
 */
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

/*
 * chooseWord lets the player choose a word and then decides if its a legitimate word or not.
 */
void chooseWord(Boggle boggle){

    string inputWord;
    int playerScore = 0;
    while(true){
        cout << "Type a word (or press Enter to end your turn): ";
        getline(cin, inputWord);
        string word = toUpperCase(inputWord);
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
             cout<<endl;
        }else if(lettersInWord < minWordLenght){
            cout << "That word is not long enough. " << endl;
            boardPrinting(boggle);
            cout<<endl;
        }else if(!Lexicon(boggle.DICTIONARY_FILE).contains(word)){
            cout << "That word is not in the dictionary. " << endl;
            boardPrinting(boggle);
            cout<<endl;
        }else if(!boggle.isWordOnBoard(word)){
            cout << "That word can't be formed on this board." << endl;
            boardPrinting(boggle);
            cout<<endl;
        }else{
            boggle.playerWords.add(word);
            playerScore += lettersInWord - 3;
            cout << "You found a new word! "<< word<<endl;
            boardPrinting(boggle);
            cout << endl << "Your words ("<< boggle.playerWords.size() <<"): " << boggle.playerWords.toString() << endl;
            cout << "Your score: ("<< playerScore <<")" << endl;
        }
    }
    cout <<endl<< "It's my turn!" << endl;

    //Ai finds the remaning words and prints it out
    boggle.findWord();
    cout << "My words ("<< boggle.aiWords.size() <<"): " << boggle.aiWords.toString() << endl;
    cout << "My score: ("<< boggle.aiScore <<")" << endl;

    //Calculate the scores between the ai and the player.
    if(boggle.aiScore > playerScore){
        cout << "Ha ha ha, I destroyed you. Better luck next time, puny human! "<<endl;
    }else{
        cout << "WOW, you defeated me! Congratulations! "<< endl;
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








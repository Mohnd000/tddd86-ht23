// This is the .cpp file you will edit and turn in.
// We have provided a minimal skeleton for you,
// but you must finish it as described in the spec.
// Also remove these comments here and add your own.
// TODO: remove this comment header and replace it with your own

#include <sstream>
#include "Boggle.h"
#include "random.h"
#include "shuffle.h"
#include "strlib.h"

#include "lexicon.h"


using namespace std;



static const int NUM_CUBES = 16;   // the number of cubes in the game
static const int CUBE_SIDES = 6;   // the number of sides on each cube
static string CUBES[NUM_CUBES] = {        // the letters on all 6 sides of every cube
   "AAEEGN", "ABBJOO", "ACHOPS", "AFFKPS",
   "AOOTTW", "CIMOTU", "DEILRX", "DELRVY",
   "DISTTY", "EEGHNW", "EEINSU", "EHRTVW",
   "EIOSST", "ELRTTY", "HIMNQU", "HLNNRZ"
};
// TODO: implement the members you declared in Boggle.h


string Boggle::boardOfLetters(){

    cout <<"boardOfLetters" << endl;

    board = "";
    shuffle(CUBES,16);
    for (int i = 0; i < NUM_CUBES; i++)
    {
        int j = randomInteger(0,CUBE_SIDES-1);

         board += CUBES[i][j];
    }
    return board;
}

void Boggle::addToLex(){

    Lexicon l;
    l.addWordsFromFile(DICTIONARY_FILE);
    for(string word:l){

        if(word.size() >= 4){
            lex.add(word);
        }
    }
}

void Boggle::boardChecking(){

//    for (char c : board){
//        findNighbours(c);
//    }

    findNighbours(board[5]);


}


string Boggle::findNighbours(char c){

    /*

      [a0,  b1, c2, d3]
      [e4,  f5, g6, h7]
      [i8,  j9, k10,l11]
      [m12, n13,o14,p15]*/

    cout << "C: "<< c << endl;

    int f[] = { -1, 1, -4, 4, -3, 3, -5, 5 };
    string chars;
        for(int j =0; j< 8; j++){
            //char visited = c;

            if (isValid( c) && 0 <= board.find(c)+f[j] && board.find(c)+f[j] < 16){

                chars+= board[board.find(c) + f[j]];


               //chars.push_back( board[board.find(c) + f[j]]);
            } /*else{

                findWord2(chars, board, c  );

            }*/
        }
        cout << "C: "<< c << endl;



      checkInDic(chars, c);



}


void Boggle::checkInDic(string chars,char c){


    for(char letter : chars){
        string prefixTry = prefix;
        prefixTry += c;
        prefixTry += letter;

        if(lex.containsPrefix(prefixTry)){
            prefix = prefixTry;
            cout << "prefix: " << prefix << endl;
            cout << "prefixTry: " << prefixTry << endl;
            findNighbours(letter);
        }
    }
}




bool Boggle::isValid(char i){
    int g[] = { 0, 3, 4, 7, 8, 11, 12, 15 };

    for (int j =0; j <8; j++){
        if (board.find(i) == g[j] ){
            return false;
        }
    }
    return true;
}
string Boggle::findWord2(vector<char> chars, string board, char c){

    cout << " findWord2 " << endl;

}













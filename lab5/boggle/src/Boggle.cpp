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
#include <iostream>
#include "map.h"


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

    for(int i = 0; i < NUM_CUBES;i++){

        cout << "boardChecking!!!!1 " << endl;

        findNighbours(i);

    }
}

void Boggle::findNighbours(int index){

    /*
      [a0,  b1, c2, d3]
      [e4,  f5, g6, h7]
      [i8,  j9, k10,l11]
      [m12, n13,o14,p15]*/

    visited.put(index,board[index]);

    cout << "C: "<< board[index] << endl;

    int f[] = {-1,3,-5,-4,4,1,-3,5};
    map<int,char> chars;

        for(int j =0; j< 8; j++){

                    if(0 <= index+f[j] && index+f[j] < 16 &&   !visited.containsKey(index+f[j])  )  {

                        if (isValid(index)){
                        //chars+= board[index + f[j]];

                        chars.insert({index + f[j] , board[index + f[j]]});

                        //chars->append(index + f[j]);

                        }else{
                        if(index % 2 == 0 && j > 2){
                           // chars+= board[index + f[j]];
                            chars.insert({index + f[j] , board[index + f[j]]});
                        }else if (index % 2 != 0 && j < 5) {
                            //chars+= board[index + f[j]];
                            chars.insert({index + f[j] , board[index + f[j]]});
                        }
                        }
                    }
                }

        checkInDic(chars, index);
}


void Boggle::checkInDic(map<int,char> chars,int index){

    map<int,char>::iterator iterator = chars.begin();

    while(iterator != chars.end()){
        iterator++;

        string prefixTry = prefix;
        if(prefix == ""){

            prefixTry += board[index];}

            int i = iterator->first;
            prefixTry += chars[i];

        if(lex.containsPrefix(prefixTry)){
            prefix = prefixTry;
            cout << "prefix: " << prefix << endl;
          //  cout << "prefixTry: " << prefixTry << endl;
            findNighbours(i);
        }
    }
}

bool Boggle::isWordOnBoard(string word){


    int wordSize = board.size();
    for (int i =0; i < wordSize-1; i++){
        Map<int,char> nighbours = getNighbours(board.find(word[i]));


        cout <<"word[i]: " << word[i] << endl;
        cout <<"nighbours[c]: " << nighbours.get(board.find(word[i+1])) << endl;
        if(!nighbours.containsKey(word[i+1]))
            cout <<"done " <<  endl;

         return false;

    }
    return true;
}

bool Boggle::isValid(int index){
    int g[] = { 0, 3, 4, 7, 8, 11, 12, 15 };
    int placeInBoard = index;

    for (int j =0; j <8; j++){
        if (placeInBoard == g[j] ){
            return false;
        }
    }
    return true;
}


Map<int,char> Boggle::getNighbours(int index){


    visited.put(index,board[index]);



    int f[] = {-1,3,-5,-4,4,1,-3,5};
    Map<int,char> chars;

        for(int j =0; j< 8; j++){

                    if(0 <= index+f[j] && index+f[j] < 16 &&   !visited.containsKey(index+f[j])  )  {

                        if (isValid(index)){
                        //chars+= board[index + f[j]];

                        chars.put(index + f[j] , board[index + f[j]]);

                        //chars->append(index + f[j]);

                        }else{
                        if(index % 2 == 0 && j > 2){
                           // chars+= board[index + f[j]];
                            chars.put(index + f[j] , board[index + f[j]]);
                        }else if (index % 2 != 0 && j < 5) {
                            //chars+= board[index + f[j]];
                            chars.put(index + f[j] , board[index + f[j]]);
                        }
                        }
                    }
                }
        return chars;

}














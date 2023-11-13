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


Grid<char> Boggle::boardOfLetters(){

    boardGrid.resize(BOARD_SIZE,BOARD_SIZE);
    shuffle(CUBES,16);
    int i=0;

    while (i < NUM_CUBES){
        for (int x=0; x<BOARD_SIZE;x++){
            for (int y=0; y<BOARD_SIZE;y++){
                    int j = randomInteger(0,CUBE_SIDES-1);
                    boardGrid.set(x,y,CUBES[i][j]);
                    i++;
                }
            }
        }
    shuffle(boardGrid);
    return boardGrid;
}

Grid<char> Boggle::boardToGrid(string & board){

    boardGrid.resize(BOARD_SIZE,BOARD_SIZE);
    int i=0;
    int totalBoardSize = board.size();

    while(i<totalBoardSize){
        for (int x=0; x<BOARD_SIZE;x++){
            for (int y=0; y<BOARD_SIZE;y++){
                boardGrid.set(x,y,board[i]);
                i++;
                }
            }
    }
    return boardGrid;
}
void Boggle::findWord(){

    for(int i=0; i<BOARD_SIZE;i++){
        for(int j=0;j<BOARD_SIZE;j++){

            pair<int,int> index(i,j);
            visited.clear();
            visited.add(index);
            findNeighbours(index);
            prefix = boardGrid.get(i,j);
            findWordRecursive();

        }
    }
    cout << words.toString() << words.size() << endl;

}
void Boggle::addToLex(){

    Lexicon l;
    l.addWordsFromFile(DICTIONARY_FILE);
    for(string word:l){
        for(char c:boardGrid){
            if(word.size() >= 4  && word[0] == tolower(c)){
            lex.add(word);
            }
    }}


}
void Boggle::findNeighbours(const pair<int,int>  & index){

    /*
      [a0.0,  b1, c2, d3]
      [e4,  f5, g6, h7]
      [i8,  j9, k10,l11]
      [m12, n13,o14,p15]
*/
    neighbours.clear();
    string chars;
    for(int i =-1; i<= 1; i++){
        for(int j=-1;j<= 1;j++){
            int x= index.first+i;
            int y= index.second+j;
            pair<int,int> newIndex(x,y);
            if(0 <= x && x<boardGrid.nCols && 0 <= y && y<boardGrid.nRows && !visited.contains(newIndex)){
                neighbours.put(newIndex,boardGrid.get(x,y));
                chars+=boardGrid.get(x,y);
            }
        }
    }
       // cout << chars <<endl;
    //return neighbours;
}
void Boggle::findWordRecursive(){
    Lexicon usedPrefix;
    Map<pair<int,int>, char> Oldneighbours = neighbours;
    for ( const auto neighbourPair : Oldneighbours){
        char letter = Oldneighbours.get(neighbourPair);
        prefix += letter;
        cout << "prefix: "<<prefix << endl;

        if (!usedPrefix.contains(prefix) & lex.containsPrefix(prefix) ) {
            if (prefix.size() >= 4){
                if(lex.contains(prefix) && !words.contains(prefix) && !playerWords.contains(prefix)){
                    cout<< prefix << " exists  " <<   endl;
                    words.add(prefix);

                }
                visited.add(neighbourPair);
                findNeighbours(neighbourPair);
                findWordRecursive();

            }else{
                visited.add(neighbourPair);
                findNeighbours(neighbourPair);
                findWordRecursive();
            }
        }else{
            usedPrefix.add(prefix);
        }
        prefix.pop_back();
        visited.remove(neighbourPair);
    }
    cout << "Done" << endl;
}
bool Boggle::isWordOnBoard(string & word){

    string wordCopy = word;
    bool check  = false;
    for(int i=0; i<BOARD_SIZE;i++){
        for(int j=0;j<BOARD_SIZE;j++){
            if(wordCopy[0] == boardGrid.get(i,j)){
                pair<int,int> newIndex(i,j);
                findNeighbours(newIndex);
                for (const auto neighbour : neighbours){
                    if (neighbours.get(neighbour) == wordCopy[1]){
                        check = true;
                        wordCopy.erase(0,1);
                    }
                }
                if(!check){
                    return false;
                }else if (isWordOnBoard(wordCopy)){
                    return true;
                }
            }
        }
    }
    if( wordCopy.size()==1)return true;
        return false;
}



/*
    int c = 0;
    int wordSize = word.size()-1;
    bool check  = false;
    Map<pair<int,int>, char> firstNeighbours;
    while(c < wordSize){
        for(int i=0; i<BOARD_SIZE;i++){
            for(int j=0;j<BOARD_SIZE;j++){


                if(word[c] == boardGrid.get(i,j)){

                    pair<int,int> newIndex(i,j);
                    firstNeighbours = findNeighbours(newIndex);
                    for (const auto neighbour : firstNeighbours){
                        if (firstNeighbours.get(neighbour) == word[c+1]){

                            check = true;
                        }
                    }
                    if(!check){
                        return false;
                    }
                }

            }
        }
        c++;
    }
    return true;*/




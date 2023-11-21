/*
 * The header file of boggle
 */

// albal207
// mohal172

#ifndef _boggle_h
#define _boggle_h

#include <iostream>
#include <string>

#include"lexicon.h"
#include"map.h"
#include"grid.h"
#include"vector.h"
#include"set.h"

using namespace std;





class Boggle {

public:
    // things that will be used outside boggle.cpp
    const string DICTIONARY_FILE = "EnglishWords.dat";
    const int MIN_WORD_LENGTH = 4;
    const int BOARD_SIZE = 4;

    Set<string> playerWords;
    Grid<char> boardGrid;
    void addToLex();
    Grid<char> boardOfLetters();
    bool isWordOnBoard(string & word);
    void findWord();
    Grid<char> boardToGrid(string & board);
    Set<string> aiWords;
    int aiScore=0;
private:
    // things that will only be used outside in boggle.cpp
    void findNeighbours(const pair<int,int>  & index);
    void findWordRecursive(const pair<int,int> & index);
    string prefix;
    Lexicon EngDic;
    Set<pair<int,int>> visited;
    Map<pair<int,int>, char> neighbours;



};

#endif

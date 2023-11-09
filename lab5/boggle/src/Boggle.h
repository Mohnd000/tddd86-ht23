// This is the .h file you will edit and turn in.
// We have provided a minimal skeleton for you,
// but you must finish it as described in the spec.
// Also remove these comments here and add your own, as well as on the members.
// TODO: remove this comment header and replace it with your own

#ifndef _boggle_h
#define _boggle_h

#include <iostream>
#include <string>
// TODO: include any other header files you need
#include <vector>
#include"lexicon.h"
#include"map.h"


using namespace std;
static string board;
static string prefix;
static Lexicon lex;



class Boggle {

public:
    const string DICTIONARY_FILE = "EnglishWords.dat";
    const int MIN_WORD_LENGTH = 4;
    const int BOARD_SIZE = 4;



    Map<int,char> visited;



    // TODO: decide the public member functions and declare them

    string boardOfLetters();
    void findNighbours(int index);
    bool isValid(int index);
    void checkInDic(map<int,char> chars,int index);
    void boardChecking();
    bool isWordOnBoard(string word);
    Map<int,char> getNighbours(int index);

    void addToLex();


private:
    // TODO: decide the private member variables/functions and declare them


};

#endif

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


using namespace std;
static string board;
static string prefix;
static Lexicon lex;


class Boggle {

public:
    const string DICTIONARY_FILE = "EnglishWords.dat";
    const int MIN_WORD_LENGTH = 4;
    const int BOARD_SIZE = 4;







    // TODO: decide the public member functions and declare them

    string boardOfLetters();
    string findNighbours(char c);
    bool isValid( char i);
    string findWord2(vector<char> chars, string board, char c);
    void checkInDic(string chars,char c);
    void boardChecking();

    void addToLex();


private:
    // TODO: decide the private member variables/functions and declare them


};

#endif

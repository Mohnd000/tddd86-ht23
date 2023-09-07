#include <fstream>
#include <iostream>
#include <string>
#include <queue>
#include <stack>
using namespace std;

const string ALPHABET  = "abcdefghijklmnopqrstuvwxyz";

int main() {
    cout << "Welcome to TDDD86 Word Chain." << endl;
    cout << "If you give me two English words, I will transform the" << endl;
    cout << "first into the second by changing one letter at a time." << endl;
    cout << endl;
    string wordOne;
    string wordTwo;
    //cout << "Please type two words: ";

        string w;
        string fileName = "dictionary";
        ifstream input(w);
        input.open(fileName.c_str());   
        getline(input,w);
        cout << w << endl;
        getline(input,w);
        cout << w << endl;
        getline(input,w);
        cout << w << endl;
        getline(input,w);
        cout << w << endl;
        getline(input,w);
        cout << w << endl;

//cin >> wordOne >> wordTwo ;
//cout << " Chain from data back to code: " << endl;
    return 0;
}
void checkDict(string word){}
void wordChain(char wordOne , char wordTwo){

    queue<stack<char>> Q;
    stack<char> S;
    S.push(wordOne);
    Q.push(S);

    while(!Q.empty()){
       stack<char> stack = Q.front();
       Q.pop();
       if(S.top() == wordTwo){
           cout << S.top() << endl;
       }
       else {
           string w;
               string fileName = "dictionary";
               ifstream input(w);
               input.open(fileName.c_str());
            getline(input,w);
            cout << w << endl;
       }
    }

    /*
    e l s e :
    f o r each valid English word that is a neighbour (differs
    by 1 letter) of the word at the top of the stack:
    i f that neighbour word has not already been used in a ladder before:
    create a copy of the current chain stack
    put the neighbour word at the top of the copy stack
    add the copy stack to the end of the queue
*/

}

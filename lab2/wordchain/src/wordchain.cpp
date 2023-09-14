#include <fstream>
#include <iostream>
#include <string>
#include <queue>
#include <stack>
#include <set>
#include <cmath>
#include <typeinfo>
#include <vector>
#include <algorithm>
#include <map>
#include <unordered_set>

using namespace std;
const string ALPHABET  = "abcdefghijklmnopqrstuvwxyz";
void wordChain(const string& wordOne , string wordTwo);

int main() {
    cout << "Welcome to TDDD86 Word Chain." << endl;
    cout << "If you give me two English words, I will transform the" << endl;
    cout << "first into the second by changing one letter at a time." << endl;
    cout << endl;

    string wordOne;
    string wordTwo;


    cout << "Please type two words: ";
    cin >> wordOne >> wordTwo ;
    cout << "Chain from data back to code: " << endl;
    wordChain( wordOne ,  wordTwo);
    cout << endl;

    return 0;
}

void wordChain(const string& wordOne , string wordTwo){

    unordered_set<string> dictionary;
    string w;
    ifstream MyReadFile("dictionary.txt");
    while (getline(MyReadFile,w)) {
    dictionary.insert(w);
           }
    MyReadFile.close();

    int wSize = wordOne.size();

    queue<stack<string>> Q;
    stack<string> S;
    S.push(wordOne);
    Q.push(S);

    unordered_set<string> visitedW;
    visitedW.insert(wordOne);

    while(!Q.empty()){

       stack<string> currentChainStack = Q.front();
       Q.pop();

       if(currentChainStack.top() == wordTwo){
           while(!currentChainStack.empty()){
           cout << currentChainStack.top() << " ";
           currentChainStack.pop();
            }
           queue<stack<string>> Qempty;
           Q = Qempty;

       }else{
           for (int i=0;i < wSize;i++){
               for (char letter : ALPHABET){
                   string newWord = currentChainStack.top();

                   newWord[i]= letter;

                   unordered_set<string>::const_iterator w = dictionary.find (newWord);
                   unordered_set<string>::const_iterator v = visitedW.find (newWord);

                   if(!(w == dictionary.end()) && (v == visitedW.end()) ){
                           stack<string> copyStack = currentChainStack;
                           copyStack.push(newWord);
                           Q.push(copyStack);
                           visitedW.insert(newWord);
                             }
                    }
                }
         }
    }
}

//bool chickVisitedList(unordered_set<string> visitedW,string word){

//    auto it = visitedW.find(word);
//    if (it != visitedW.end()){
//        return true;
//    }else{
//        return false;
//    }
//        }




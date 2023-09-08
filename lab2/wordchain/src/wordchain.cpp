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

using namespace std;
const string ALPHABET  = "abcdefghijklmnopqrstuvwxyz";
bool checkDict(string w);
void wordChain(const string& wordOne , string wordTwo);
set< string> getDict();
int findIndexOfAlphabets(char l);

int main() {




    cout << "Welcome to TDDD86 Word Chain." << endl;
    cout << "If you give me two English words, I will transform the" << endl;
    cout << "first into the second by changing one letter at a time." << endl;
    cout << endl;

    string wordOne;
    string wordTwo;

    cout << "Please type two words: ";
    cin >> wordOne >> wordTwo ;

    cout <<   *getDict().find(wordOne) << endl;

    wordChain( wordOne ,  wordTwo);
    //cout << " Chain from data back to code: " << endl;

    return 0;
}

void wordChain(const string& wordOne , string wordTwo){
    int wSize = wordOne.size();
    int ALPHABET_size = ALPHABET.size();
    string newWord = wordOne;
    queue<stack<string>> Q;
    stack<string> S;
    stack<string> copyS;
    //map<int,string> map;

    vector<pair<string, int>> vector;
    int indexOfWordOne =getDict().find(wordOne)->front();
    S.push(wordOne);
    Q.push(S);

    while(!Q.empty()){
       //stack<string> stack = Q.front();
       //Q.pop();
       if(S.top() == wordTwo){
           cout << S.top() << endl;
       }
       else {
           int index;
           for (int i=0;i < wSize;i++){
               for (int j = 0; j <  ALPHABET_size; j++){
               newWord[i]= ALPHABET[j];
               if(checkDict(newWord)){
                   index = getDict().find(newWord)->front();
                   int difference= abs(index - indexOfWordOne);
                   vector.push_back(make_pair(newWord,difference));
               }
               newWord = wordOne;
           }}
           sort(vector.begin(),vector.end());
           copyS = S;

           S.push(vector.front().first);

           Q.push(S);
           vector.clear();



           cout <<   Q.back().top()  << endl;
           Q.back().pop();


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
    42098

*/

}

bool checkDict(string w){

auto it = getDict().find(w);
if (it != getDict().end()){
    return true;
}else{
    return false;
}
    }
int findIndexOfAlphabets(char l){
    map<int, char> ALPHABET_map;
    for ( int i = 0; i <26 ; i++){
         ALPHABET_map.insert({i,ALPHABET[i]});
         if(ALPHABET[i] == l){
             return i;
         }
    }
}

set<string> getDict(){
    set<string> set;
    string w;
    ifstream MyReadFile("dictionary.txt");
    while (getline(MyReadFile,w)) {
    set.insert(w);
           }
    MyReadFile.close();
   // cout << map.equal_range(267751).first->first << ":" << map.equal_range(267751).first->second << endl;
return set;
}


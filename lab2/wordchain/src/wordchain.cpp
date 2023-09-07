#include <fstream>
#include <iostream>
#include <string>
#include <queue>
#include <stack>
#include <map>
#include <cmath>

using namespace std;

const string ALPHABET  = "abcdefghijklmnopqrstuvwxyz";


void checkDict(string w1,string w2,int part);
void wordChain(string wordOne , string wordTwo);
map<int, string> getDict();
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

    wordChain( wordOne ,  wordTwo);
    //cout << " Chain from data back to code: " << endl;

    return 0;
}

void wordChain(string wordOne , string wordTwo){

    queue<stack<string>> Q;
    stack<string> S;
    S.push(wordOne);
    Q.push(S);

    while(!Q.empty()){
       stack<string> stack = Q.front();
       Q.pop();
       if(S.top() == wordTwo){
           cout << S.top() << endl;
       }
       else {
           checkDict( wordOne, wordTwo,getDict().size());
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
    42196

*/

}


void checkDict(string w1,string w2,int part){
    int length = w1.size();
    char firstLetter = w1[0];
    int firstLetterIndex =findIndexOfAlphabets(firstLetter) ;

    if(findIndexOfAlphabets(getDict().equal_range(round(part/2)).first->second[0]) < firstLetterIndex   ){
         checkDict( w1, w2, (part*3)/4);
    }
    else if(findIndexOfAlphabets(getDict().equal_range(round(part/2)).first->second[0]) > firstLetterIndex   ){
         checkDict( w1, w2, part/4);
    }
    else if(findIndexOfAlphabets(getDict().equal_range(round(part/2)).first->second[0]) == firstLetterIndex   ){



      cout <<  getDict().equal_range(1000).first->second << endl;
            bool found = false;
            for(int j = 1; j > length ;j++ ){
            for(int i = round(part/2); i < part;i++ ){

               if( getDict().equal_range(i).first->second == w1){

                   found = true;

                   cout << i << endl;

               }




            }
            if(found == false){

                for(int r = round(part/2); r > part/4 ;r-- ){

                   if( getDict().equal_range(r).first->second == w1){

                       cout << r << endl;


                   }




                }


            }

            }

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

map<int, string> getDict(){
    map<int, string> map;
    int i = 1;
    string w;
    ifstream MyReadFile("dictionary.txt");
    while (getline(MyReadFile,w)) {
     map.insert({i,w});
     i++;
           }
    MyReadFile.close();

   // cout << map.equal_range(267751).first->first << ":" << map.equal_range(267751).first->second << endl;
return map;






}

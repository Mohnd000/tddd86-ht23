#include <iostream>
#include <string>
#include <unordered_set>
#include <fstream>
#include <unordered_map>
#include <vector>



using namespace std;
const string ALPHABET  = "abcdefghijklmnopqrstuvwxyz";
void evilHangman(int length,string answer,int guesses,unordered_map<string,vector<string>> familyWords,string family);

int main() {
    cout << "Welcome to Hangman." << endl;

    int length;
    int guesses;
    bool askForLength = true;

    unordered_map<string,vector<string>> familyWords;
    string family;

    while (askForLength){

        cout << "Choose the length of the word! " << endl;
        cin >> length;

        for (int i = 0; i < length ; i++){
            family += '-';
        }
        string w;
        ifstream MyReadFile("dictionary.txt");
        while (getline(MyReadFile,w)) {
            int wordSize = w.size();
            if(wordSize == length ){
                familyWords[family].push_back(w);
                askForLength=false;
               }
        }
        MyReadFile.close();
    }

    cout << "How many guesses would you like? " << endl;
    cin >> guesses;

    string answer;

    cout << "Would you like to know how many guesses you have left? (Answer with yes or no )" << endl;
    cin >> answer;

    evilHangman(length, answer, guesses, familyWords,family);

    return 0;
}

void lastOption(){

    cout << "Play again? (Answer with yes or no ) " << endl;
    string ans;
    cin >> ans;
    if(ans == "yes"){
       cout << endl<<endl<<endl<<endl<<endl<<endl<<endl;
        main();
    }else{
    return;}

}

void evilHangman(int length,string answer,int guesses,unordered_map<string,vector<string>> familyWords,string family){
    int indexOf_ = family.find('-');

    if(indexOf_ == -1){
        cout << "YOU WIN! " << endl;
        return lastOption();
    }


    else if(guesses == 0){
        cout << "YOU LOSE! " << endl;
        cout << "The word was " << familyWords[family].front()<< endl;
       return lastOption();
    }

    cout << family << endl;

    if(answer == "yes"){
        cout << "Guesses left : "  << guesses << endl;
    }

    char l ;
    cout << "Make a new guess!  " << endl;
    cin >> l;


    while(ALPHABET.find(l) > ALPHABET.size()){

// cout << ALPHABET.find(l) << endl;

        cout << "Wrong guess, make another guess! " << endl;
        cin >> l;
    }


    vector<string> newV =familyWords[family];
    vector<string>::iterator it = newV.begin();
    familyWords.clear();

    while (it != newV.end())
    {

// cout << (*it) << " index ";
// cout << (*it).find(l) << endl;
// int key =(*it).find(l);





        string wordForm;


        // this fol-loop sorts every word with it's family as a key
        for(int r = 0; r < length; r++ ){
            if ((*it)[r] == l){
                wordForm += l;
            }else{
                wordForm += family[r];
            }
        }

        familyWords[wordForm].push_back((*it));
            it++;
        }

//cout << familyWords[family].size() << endl;




    // this fol-loop adds the biggest family to the pair
    pair<int,string> pair = {0,""};
    for (unordered_map<string, vector<string>>::iterator iterator = familyWords.begin();
           iterator != familyWords.end();
           iterator++){
        int familySize = (*iterator).second.size();
        if(pair.first < familySize){
            pair.first = familySize;
            pair.second =  (*iterator).first;

        }
//   cout  << (*iterator).second.size() <<  endl;
    }
// cout  << pair.first << "  " << pair.second << endl;

    int leftGuesses = guesses;
    if(pair.second ==family ){ leftGuesses--;}
    evilHangman(length, answer, leftGuesses,familyWords,pair.second);

}

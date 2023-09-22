/* This code implements the "Evil Hangman" game,
 * where the player tries to guess a word of a given length.
 * Throughout the game, the word is dynamically changed in an "evil" strategy
 * to make it more challenging for the player to guess correctly.
 *
 * /albal207
 * /mohal172
*/

#include <iostream>
#include <string>
#include <unordered_set>
#include <fstream>
#include <unordered_map>
#include <vector>
using namespace std;



const string ALPHABET  = "abcdefghijklmnopqrstuvwxyz";


void evilHangman(int length,string answer,int guesses,unordered_map<string,vector<string>> wordFamilies,string family);
void lastOption();

/*
 * The main function for running the "Evil Hangman" game.
 *
 * This function initializes the game, including asking for the word length,
 * loading words from a dictionary file, and starting the game loop.
 */
int main() {
    cout << "Welcome to Hangman." << endl;

    int wordLength;
    int allowedGuesses;
    bool askForLength = true;

    unordered_map<string,vector<string>> familyWords;
    string family;

    while (askForLength){

        cout << "Choose the length of the word! " << endl;
        cin >> wordLength;

        for (int i = 0; i < wordLength ; i++){
            family += '-';
        }

        string word;
        ifstream dictionaryFile("dictionary.txt");

        while (getline(dictionaryFile,word)) {
            int wordSize = word.size();
            if(wordSize == wordLength ){
                familyWords[family].push_back(word);
                askForLength=false;
               }
        }

        dictionaryFile.close();
    }

    cout << "How many guesses would you like? " << endl;
    cin >> allowedGuesses;

    string answer;

    cout << "Would you like to know how many guesses you have left? (Answer with yes or no )" << endl;
    cin >> answer;

    evilHangman(wordLength, answer, allowedGuesses, familyWords,family);

    return 0;
}

// Function to handle the last option, i.e., whether to play again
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

// The core function that implements the "Evil Hangman" game logic.
void evilHangman(int length,string answer,int allowedGuesses,unordered_map<string,vector<string>> wordFamilies,string currentWordFamily){
    int indexOf_ = currentWordFamily.find('-');

    if(indexOf_ == -1){
        cout << currentWordFamily << endl;
        cout << "YOU WIN! " << endl;
        return lastOption();
    }else if(allowedGuesses == 0){
        cout << "YOU LOSE! " << endl;
        cout << "The word was " << wordFamilies[currentWordFamily].front()<< endl;
       return lastOption();
    }

    cout << currentWordFamily << endl;

    if (answer == "yes"){
        cout << "Guesses left : "  << allowedGuesses << endl;
    }

    char guessedLetter;
    cout << "Make a new guess!  " << endl;
    cin >> guessedLetter;

    while(ALPHABET.find(guessedLetter) > ALPHABET.size()){
        cout << "Wrong guess, make another guess! " << endl;
        cin >> guessedLetter;
    }


    vector<string> newWordVector = wordFamilies[currentWordFamily];
    vector<string>::iterator it = newWordVector.begin();
    wordFamilies.clear();

    while (it != newWordVector.end()){
        string wordForm;

        //// This inner loop generates word families based on the guessed letter
        for(int i = 0; i < length; i++ ){
            if ((*it)[i] == guessedLetter){
                wordForm += guessedLetter;
            }else{
                wordForm += currentWordFamily[i];
            }
        }

        wordFamilies[wordForm].push_back((*it));
            it++;
        }


    //// This loop selects the largest word family
    pair<int,string> largestFamily = {0,""};
    for (unordered_map<string, vector<string>>::iterator iterator = wordFamilies.begin();
           iterator != wordFamilies.end();
           iterator++){
        int familySize = (*iterator).second.size();
        if(largestFamily.first < familySize){
            largestFamily.first = familySize;
            largestFamily.second =  (*iterator).first;
        }
    }


    int leftGuesses = allowedGuesses;

    if(largestFamily.second ==currentWordFamily ){
        leftGuesses--;
    }

    evilHangman(length, answer, leftGuesses,wordFamilies,largestFamily.second);
}

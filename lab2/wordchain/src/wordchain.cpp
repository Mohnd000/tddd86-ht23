/*This code implements a word chain generator,
 * allowing users to find a sequence of words transforming one English word
 * into another by changing one letter at a time
 *
 * /albal207
 * /mohal172
*/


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

const string ALPHABET = "abcdefghijklmnopqrstuvwxyz";

// Function to find a word chain between two words
void findWordChain(const string& startWord, const string& endWord, unordered_set<string>& wordSet);

// Function to check if a word is in the visited set
bool isWordVisited(const unordered_set<string>& visitedWords, const string& word);

// Function to generate new words by changing one letter
vector<string> generateNextWords(const string& word, const unordered_set<string>& wordSet);

int main() {
    cout << "Welcome to TDDD86 Word Chain." << endl;
    cout << "If you give me two English words, I will transform the" << endl;
    cout << "first into the second by changing one letter at a time." << endl;
    cout << endl;

    string startWord;
    string endWord;

    cout << "Please type two words: ";
    cin >> startWord >> endWord;

    unordered_set<string> wordSet;
    string dictionaryWord;
    ifstream dictionaryFile("dictionary.txt");

    // Load words from the dictionary file into the unordered set
    while (getline(dictionaryFile, dictionaryWord)) {
        wordSet.insert(dictionaryWord);
    }
    dictionaryFile.close();

    cout << "Chain from " << startWord << " back to " << endWord << ": " << endl;

    // Find and display the word chain
    findWordChain(startWord, endWord, wordSet);

    cout << endl;

    return 0;
}



// Finds a word chain between two words using a breadth-first search algorithm
void findWordChain(const string& startWord, const string& endWord, unordered_set<string>& wordSet) {
    queue<stack<string>> wordStackQueue;
    stack<string> currentWordStack;
    currentWordStack.push(startWord);
    wordStackQueue.push(currentWordStack);

    unordered_set<string> visitedWords;
    visitedWords.insert(startWord);

    while (!wordStackQueue.empty()) {
        stack<string> currentChainStack = wordStackQueue.front();
        wordStackQueue.pop();

        if (currentChainStack.top() == endWord) {
            while (!currentChainStack.empty()) {
                cout << currentChainStack.top() << " ";
                currentChainStack.pop();
            }
            queue<stack<string>> emptyQueue;
            wordStackQueue = emptyQueue;
        } else {
            vector<string> nextWords = generateNextWords(currentChainStack.top(), wordSet);
            for (const string& newWord : nextWords) {
                if (!isWordVisited(visitedWords, newWord)) {
                    stack<string> copyStack = currentChainStack;
                    copyStack.push(newWord);
                    wordStackQueue.push(copyStack);
                    visitedWords.insert(newWord);
                }
            }
        }
    }
}


// Checks if a word is in the visited set
bool isWordVisited(const unordered_set<string>& visitedWords, const string& word) {
    return visitedWords.find(word) != visitedWords.end();
}


// Generates new words by changing one letter at a time and checks their validity.
vector<string> generateNextWords(const string& word, const unordered_set<string>& wordSet) {
    int wordSize = word.size();
    vector<string> nextWords;

    for (int i = 0; i < wordSize; i++) {
        for (char letter : ALPHABET) {
            string newWord = word;
            newWord[i] = letter;

            if (wordSet.find(newWord) != wordSet.end()) {
                nextWords.push_back(newWord);
            }
        }
    }

    return nextWords;
}

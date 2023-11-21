/*
 * boggle implements all the logic and algorithms for the game.
*/

//albal207
//mohal172


#include <sstream>
#include "Boggle.h"
#include "random.h"
#include "shuffle.h"
#include "strlib.h"

static const int NUM_CUBES = 16;   // the number of cubes in the game
static const int CUBE_SIDES = 6;   // the number of sides on each cube
static string CUBES[NUM_CUBES] = {        // the letters on all 6 sides of every cube
   "AAEEGN", "ABBJOO", "ACHOPS", "AFFKPS",
   "AOOTTW", "CIMOTU", "DEILRX", "DELRVY",
   "DISTTY", "EEGHNW", "EEINSU", "EHRTVW",
   "EIOSST", "ELRTTY", "HIMNQU", "HLNNRZ"
};

/*
 * boardOfLetters creates a bord using Grid.
*/
Grid<char> Boggle::boardOfLetters(){

    boardGrid.resize(BOARD_SIZE,BOARD_SIZE);
    shuffle(CUBES,NUM_CUBES);
    int i=0;

    while (i < NUM_CUBES){
        for (int x=0; x<BOARD_SIZE;x++){
            for (int y=0; y<BOARD_SIZE;y++){
                    int j = randomInteger(0,CUBE_SIDES-1);
                    boardGrid.set(x,y,CUBES[i][j]);
                    i++;
                }
            }
        }
    shuffle(boardGrid);
    return boardGrid;
}

/*
 * boardToGrid changes a string board to a Grid board.
 */
Grid<char> Boggle::boardToGrid(string & board){

    boardGrid.resize(BOARD_SIZE,BOARD_SIZE);
    int i=0;
    int totalBoardSize = board.size();

    while(i<totalBoardSize){
        for (int x=0; x<BOARD_SIZE;x++){
            for (int y=0; y<BOARD_SIZE;y++){
                boardGrid.set(x,y,board[i]);
                i++;
                }
            }
    }
    return boardGrid;
}

/*
 * findWord is the first part of the ai that eventually finds all the words on the board.
 */
void Boggle::findWord(){

    for(int i=0; i<BOARD_SIZE;i++){
        for(int j=0;j<BOARD_SIZE;j++){
            pair<int,int> index(i,j);
            visited.clear();
            visited.add(index);
            findNeighbours(index);
            prefix = boardGrid.get(i,j);
            findWordRecursive(index);
        }
    }
}


/*
 * findWordRecursive is the second part of the ai that finds all thrd using a recusive algorithem.
 */
void Boggle::findWordRecursive(const pair<int,int> & index){

    Map<pair<int,int>, char> Oldneighbours = neighbours;

    if(prefix.size()==0){
        prefix += boardGrid.get(index.first,index.second);
    }

    // Makes sure that the created prefix can form words in the dictionary.
    // And also eventually checks if there is a word in in the dictionary.
    if (!EngDic.containsPrefix(prefix)) {
        prefix.pop_back();
        visited.remove(index);
        return;
    } else if (prefix.size() >= 4&& !aiWords.contains(prefix) && !playerWords.contains(prefix)){
        if (EngDic.contains(prefix) ) {
            aiWords.add(prefix);
            aiScore += prefix.length() -3;
        }
    }

    // Finds all the nieghbours of a given letter
    pair<int,int> f[]={{-1,-1},{-1,0},{-1,1},{0,-1},{0,1},{1,-1},{1,0},{1,1}};
    for (int i =0; i<8; i++){
        int x= index.first+f[i].first;
        int y= index.second+f[i].second;
        pair<int,int> newIndex(x,y);
        if(boardGrid.inBounds(x,y)&&!visited.contains(newIndex)){
            visited.add(newIndex);
            char letter =boardGrid.get(x,y);
            prefix+=letter;

            // Send back the prefix to findWordRecursive.
            findWordRecursive(newIndex);
        }
    }
       prefix.pop_back();
       visited.remove(index);
}

/*
 *
 */
void Boggle::addToLex(){
    EngDic.addWordsFromFile(DICTIONARY_FILE);

}

/*
 * findNeighbours finds all neighbours of a given letter
 */
void Boggle::findNeighbours(const pair<int,int>  & index){

    neighbours.clear();
    for(int i =-1; i<= 1; i++){
        for(int j=-1;j<= 1;j++){
            int x= index.first+i;
            int y= index.second+j;
            pair<int,int> newIndex(x,y);
            if(boardGrid.inBounds(x,y) && !visited.contains(newIndex)){
                neighbours.put(newIndex,boardGrid.get(x,y));
            }
        }
    }
}



/*
 * isWordOnBoard is the human algorithm that makes sure that a given word can be formed on the board.
 */
bool Boggle::isWordOnBoard(string & word){

    string wordCopy = word;
    bool check  = false;
    for(int i=0; i<BOARD_SIZE;i++){
        for(int j=0;j<BOARD_SIZE;j++){
            if(wordCopy[0] == boardGrid.get(i,j)){
                pair<int,int> newIndex(i,j);
                findNeighbours(newIndex);
                for (const auto neighbour : neighbours){
                    if (neighbours.get(neighbour) == wordCopy[1]){

                        check = true;
                        wordCopy.erase(0,1);
                    }
                }
                if(!check){
                    return false;
                    //Checks the word has neighbours in the board recursively
                }else if (isWordOnBoard(wordCopy)){
                    return true;
                }
            }
        }
    }
    if( wordCopy.size()==1)return true;
        return false;
}

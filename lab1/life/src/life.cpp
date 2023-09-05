// This is the CPP file you will edit and turn in.
// Also remove these comments here and add your own.
// TODO: remove this comment header

#include <iostream>
#include "grid.h"
#include "lifeutil.h"
#include <string>
#include <fstream>
#include <typeinfo>




using namespace std;

void greating();
void checkForX(Grid<char> grid);
int main() {

    Grid<char> grid;

    greating();


    string myText = grid.toString();

    string fileName;
    cout << "Grid input file name? " << endl;
    cin >> fileName;

    ifstream input(myText);
    input.open(fileName.c_str());

    getline(input,myText);
    int rows = stoi(myText);

    getline(input,myText);
    int cols= stoi(myText);

    grid.resize(rows,cols);


        for (int i = 0; i < rows; i++) {
            getline(input,myText);
            for (int j = 0; j < cols; j++) {
            grid.set(i,j,myText[j]);

    }

}
    cout<<endl;
    cout << grid <<endl;

    checkForX(grid);
    cout << grid <<endl;

    cout << " Have a nice life! " <<endl;
    return 0;
}


void greating(){


    cout << "Welcome to the TDDD86 Game of Life, " << endl;
    cout << "a simulation of the lifecycle of a bacteria colony. " << endl;
    cout << "Cells (X) live and die by the following rules: " << endl;
    cout << "- A cell with 1 or fewer neighbours dies. " << endl;
    cout << "- Locations with 2 neighbours remain stable." << endl;
    cout << "- Locations with 3 neighbours will create life." << endl;
    cout << "- A cell with 4 or more neighbours dies." << endl;

}
void rules(int neighbour,int row,int col,Grid<char> grid);
void checkForX(Grid<char> grid ){

    int neighbour=0;


    for (int i = 0; i < grid.numRows(); i++) {
        for (int j = 0; j < grid.numCols(); j++) {

            if (grid.get(i,j) == 'X'){
                neighbour = -1;}

                for (int r = i-1; r <= i+1 ; r++) {
                    for (int t = j-1; t <= j+1 ; t++) {

                            if (grid.inBounds(r,t)){
                                    if(grid.get(r,t) == 'X'){
                                        neighbour += 1;

                                }
                    }
            }
}
              cout << neighbour << endl;
                rules(neighbour,i,j,grid);

                neighbour = 0;
}
            }}

void rules(int neighbour,int row,int col,Grid<char> grid){

    if(neighbour == 0 or neighbour == 1 ){
        grid.set(row,col,'-');
        //grid[row][col] = '-';

    }

    else if (neighbour == 3){
         grid.set(row,col,'X');
         cout << grid <<endl;

    }
    else if (neighbour >= 4 ){}















































}





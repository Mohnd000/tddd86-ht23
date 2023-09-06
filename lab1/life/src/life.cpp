/*
 * Detta är lab1.
 * koden handlar om spelet Game of life
 * authors; Albaraa Alsaleh, MOhannad Alaya
 */



#include <iostream>
#include "grid.h"
#include "lifeutil.h"
#include <string>
#include <fstream>
#include <typeinfo>


using namespace std;
void greating();
void choices(Grid<char>& grid );
void rules(int neighbour,int row,int col,Grid<char>& grid);
void checkForX(Grid<char>& grid);
void draw(const Grid<char>& grid);

/*
 * huvud programmet körs här med hjälp av main.
*/
int main() {

    Grid<char> grid;

    greating();
 cout<<endl;

    string myText = grid.toString();

    string fileName;
    cout << "Grid input file name? " ;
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

    draw( grid);

    choices(grid );

    cout << "Have a nice life! " <<endl;

    return 0;
}

/*
 * En funktion som skriver ut välkommen meddelande och förklarar reglerna
*/
void greating(){


    cout << "Welcome to the TDDD86 Game of Life, " << endl;
    cout << "a simulation of the lifecycle of a bacteria colony. " << endl;
    cout << "Cells (X) live and die by the following rules: " << endl;
    cout << "- A cell with 1 or fewer neighbours dies. " << endl;
    cout << "- Locations with 2 neighbours remain stable." << endl;
    cout << "- Locations with 3 neighbours will create life." << endl;
    cout << "- A cell with 4 or more neighbours dies." << endl;

}

/*
 * En funktion som räknar antale grannar till varje positionen i grid
*/
void checkForX(Grid<char>& grid ){

    int neighbour=0;
Grid<char> grid1 = grid;

    for (int i = 0; i < grid1.numRows(); i++) {
        for (int j = 0; j < grid1.numCols(); j++) {

            if (grid1.get(i,j) == 'X'){
                neighbour = -1;}

                for (int r = i-1; r <= i+1 ; r++) {
                    for (int t = j-1; t <= j+1 ; t++) {

                            if (grid1.inBounds(r,t)){
                                    if(grid1.get(r,t)
                                            == 'X'){
                                        neighbour += 1;

                                }
                    }
            }
}
                rules(neighbour,i,j,grid);
                neighbour = 0;
}
            }}

/*
 * En funktion som byter på innehållet av cellerna i griden beroende på antal grannar en cell har
*/
void rules(int neighbour,int row,int col,Grid<char>& grid){


    if(neighbour < 2 or neighbour >= 4 ){
        grid.set(row,col,'-');




    }

    else if (neighbour == 3){
         grid.set(row,col,'X');

    }
}

/*
 * En funktion som hanterar val
*/
void choices(Grid<char>& grid ){

    string choice;
    cout << "a)nimate, t)ick, q)uit? ";
    cin >> choice;

    if(choice == "t"){
        checkForX(grid);
        draw(grid);
        choices(grid );
    }
    else if(choice == "a"){
    while(true){
        checkForX(grid);
        draw(grid);
         pause(100);
        clearConsole();

}
    }
}

/*
 * En funktion som skriver ut koloni som text
*/
void draw(const Grid<char>& grid){

    for (int r = 0; r < grid.numRows(); r++) {
        if(r !=0){
        cout <<endl;}

        for (int c = 0; c < grid.numCols(); c++) {

        cout << grid.get(r,c);

}

}

 cout<<endl;



}


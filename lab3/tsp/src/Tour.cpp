// This is the .cpp file you will edit and turn in.
// We have provided a skeleton for you,
// but you must finish it as described in the spec.
// Also remove these comments here and add your own.
// TODO: remove this comment header

#include <iostream>
#include "Tour.h"
#include "Node.h"
#include "Point.h"
#include <cmath>


using namespace std;



Tour::Tour(Point a, Point b,Point c, Point d,Point e, Point f,Point g, Point h,Point i, Point j)
{
    // TODO: write this member create an empty tour

//ttttttttttttttttttttt

   // cout << this->size() << endl;

//    Node * next = nullptr;

//    Node dPos = Node(d,next);
//    Node* pD = &dPos;

//    Node cPos = Node(c,next);
//    Node* pC = &cPos;

//    Node bPos = Node(b,next);
//    Node* pB = &bPos;

//    Node aPos = Node(a,next);
//    Node* pA = &aPos;

//    dPos.next= pA;
//    cPos.next= pD;
//    bPos.next= pC;
//    aPos.next= pB;



//    if()




////////////////////////////// tur med en punkt//////////////////////////////////
//head = new Node(a,nullptr);
//head->next = head;
////////////////////////////////////////////////////////////////////////////////



////////////////////////////// tur med två punkt//////////////////////////////////

//Node* pD = new Node(d,nullptr);
//head = new Node(a,pD);
//pD->next = head;


////////////////////////////////////////////////////////////////////////////////


//Node* pJ = new Node(j,nullptr);
//Node* pI = new Node(i,pJ);
//Node* pH = new Node(h,pI);
//Node* pG = new Node(g,pH);
//Node* pF = new Node(f,pG);
//Node* pE = new Node(e,pF);

//Node* pD = new Node(d,pE);
//Node* pC = new Node(c,pD);
//Node* pB = new Node(b,pC);
//head = new Node(a,pB);

//pJ->next = head;

//    cout << pA << " A"<< endl;
//     cout << pB << " B"<< endl;
//      cout << pC << " C"<< endl;
//       cout << pD << " D"<< endl;




}

Tour::~Tour()
{
    // TODO: write this member free all memory used by list node


        Node* currentNode = head;
        if(currentNode != nullptr){
        currentNode = currentNode->next;
        delete currentNode;

        while (currentNode != head )
            {
                currentNode = currentNode->next;
                delete currentNode;
            }
        cout << "deleted bby" << endl;
        }
}

void Tour::show()
{
    // TODO: write this member print the tour to standard output

   Node* currentNode = head;


   if (currentNode != nullptr){
   cout << currentNode->point << " " << endl;


   currentNode = currentNode->next;
}

   while (currentNode != head )
       {
           cout << currentNode->point << " " << endl;


           currentNode = currentNode->next;

       }

}

void Tour::draw(QGraphicsScene *scene)
{
    // TODO: write this member draw the tour on scene


    Node* currentNode = head;

    int x1;
    int y1;
    if (currentNode != nullptr){
        x1 = currentNode->point.x;
        y1 = currentNode->point.y;
        currentNode = currentNode->next;

    while (currentNode != head )
        {
        scene->addLine(x1, y1, currentNode->point.x, currentNode->point.y);
        x1 = currentNode->point.x;
        y1 = currentNode->point.y;
        currentNode = currentNode->next;
        }
    scene->addLine(x1, y1, head->point.x, head->point.y);
}
//QPen pen(Qt::red);
//pen.setWidth(100);



}

int Tour::size()
{
    // TODO: write this member number of points on tour

    int tourSize = 0;
    Node* currentNode = head;



    if(currentNode==nullptr){


        return tourSize;
    }

    tourSize++;
    currentNode = currentNode->next;
    while (currentNode != head )
        {
            currentNode = currentNode->next;
            tourSize++;
        }
    return tourSize;
}

double Tour::distance()
{
    // TODO: write this member return the total distance of the tour

    double result = 0;

    Node* currentNode = head;


    if (head != nullptr){
    double x1 = currentNode->point.x;
    double y1 = currentNode->point.y;

    currentNode = currentNode->next;

    for(int i =0; i < this->size();i++){

        result += currentNode->point.distanceTo(currentNode->next->point);

      //  result += pow(pow((currentNode->point.x - x1 ),2) + pow(currentNode->point.y - y1 , 2 ) ,0.5) ;



//        result += (abs(x1 - currentNode->point.x) + abs(y1 -  currentNode->point.y)) ;
        x1 = currentNode->point.x;
        y1 = currentNode->point.y;
        currentNode = currentNode->next;
    }}
    return result;
}

void Tour::insertNearest(Point p)
{
    // TODO: write this member insert p using nearest neighbor heuristic

    Node* nearestNode;
    Node* currentNode = head;

    double nearestDistance ;
    double x1;
    double y1;


    // Testar om head(toppen av linkäde listan ) är null
    // Om det är ej null, då  tar vi det närmaste avståndet mellan head och den inmata punkten (p)

    if (head != nullptr){

        nearestDistance = p.distanceTo(head->point);

      //  nearestDistance = pow(pow((p.x - head->point.x),2) + pow(p.y- head->point.y,2),0.5) ;
        nearestNode = currentNode;
        currentNode = currentNode->next;
        x1 = currentNode->point.x;
        y1 = currentNode->point.y;
    }
    //Börjar med att ta avståndet mellan den inmata punkten och alla punkter som finns på turren
    while (currentNode != head )
        {
        double distance = p.distanceTo(currentNode->point);
     //  double distance = pow(pow((p.x - x1 ),2) + pow(p.y - y1 , 2 ) ,0.5) ;
     // Uppdatera den närmaste avsånd och den närmast nod
        if( distance < nearestDistance){
        nearestDistance = distance;
        nearestNode = currentNode;
        }
        //Ta en ny nod
            currentNode = currentNode->next;
            x1 = currentNode->point.x;
            y1 = currentNode->point.y;
        }

    // Om head är töm, skapa en head från den inmata punkten och låt den peka på sig själv
    //ANNARS skapa en helt ny nod av de inmatta punkten och lägg den efter den närmaste noden
    if(head == nullptr){
        head = new Node(p,nullptr);
        head->next = head;
    }
else{
    Node* pN = new Node(p,nearestNode->next);
    nearestNode->next = pN;
    }
}

void Tour::insertSmallest(Point p)
{
    // TODO: write this member insert p using smallest increase heuristic
        /*
         * Like Nearest Insertion,
         * Cheapest Insertion also begins with two cities.
         * It then finds the city not already in the tour that when placed between two connected cities
         * in the subtour will result in the shortest possible tour.
         * It inserts the city between the two connected cities,
         * and repeats until there are no more insertions left.*/

        Node* nearestNode;
        Node* currentNode = head;

        double tourlangdtotal = this->distance();
        double tourLangd0 =  this->distance();
        double nearestDistance ;
        double x1;
        double y1;

        double distance;
        double distance2;
        double distance3;
        double tourLangd;

        // Testar om head(toppen av linkäde listan ) är null
        // Om det är ej null, då  tar vi det närmaste avståndet mellan head och den inmata punkten (p)

        if (head != nullptr){

            nearestDistance =  p.distanceTo(head->point);
            // nearestDistance = pow(pow((p.x - head->point.x),2) + pow(p.y- head->point.y,2),0.5) ;
            nearestNode = currentNode;
            currentNode = currentNode->next;
            x1 = currentNode->point.x;
            y1 = currentNode->point.y;

        }

        //Börjar med att ta avståndet mellan den inmata punkten och alla punkter som finns på turren


        while (currentNode != head )

            {


            distance = p.distanceTo(currentNode->point);

            distance2 = p.distanceTo(currentNode->next->point);
            distance3 = currentNode->point.distanceTo(currentNode->next->point);

        // double distance = pow(pow((p.x - x1 ),2) + pow(p.y - y1 , 2 ) ,0.5) ;
        // double distance2 = pow(pow((p.x - currentNode->next->point.x ),2) + pow(p.y - currentNode->next->point.y , 2 ) ,0.5) ;
        // double distance3 = pow(pow((currentNode->point.x - currentNode->next->point.x ),2) + pow(currentNode->point.y - currentNode->next->point.y , 2 ) ,0.5) ;

            tourLangd = tourlangdtotal - distance3 +distance2 + distance;

        // Uppdatera den närmaste avsånd och den närmast nod

            if( (tourLangd0 == tourlangdtotal ) || (tourLangd < tourLangd0)){
            tourLangd0 = tourLangd;
            nearestNode = currentNode;

            }


            //Ta en ny nod
                Node*  currentNode1 = currentNode->next;
                Node*  currentNode2 = currentNode1->next;
                currentNode = currentNode2->next;

                x1 = currentNode->point.x;
                y1 = currentNode->point.y;

            }

        // Om head är töm, skapa en head från den inmata punkten och låt den peka på sig själv
        //ANNARS skapa en helt ny nod av de inmatta punkten och lägg den efter den närmaste noden

        if(head == nullptr){
            head = new Node(p,nullptr);
            head->next = head;
        }

    else{

        Node* pN = new Node(p,nearestNode->next);
        nearestNode->next = pN;

        }
}

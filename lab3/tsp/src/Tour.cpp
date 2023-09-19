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



Tour::Tour(Point a, Point b, Point c, Point d)
{
    // TODO: write this member create an empty tour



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


Node* pD = new Node(d,nullptr);
Node* pC = new Node(c,pD);
Node* pB = new Node(b,pC);
head = new Node(a,pB);

pD->next = head;


//    cout << pA << " A"<< endl;
//     cout << pB << " B"<< endl;
//      cout << pC << " C"<< endl;
//       cout << pD << " D"<< endl;





}

Tour::~Tour()
{
    // TODO: write this member free all memory used by list node


        Node* currentNode = head;
        currentNode = currentNode->next;
        delete currentNode;

        while (currentNode != head )
            {
                currentNode = currentNode->next;
                delete currentNode;
            }
        cout << "deleted bby" << endl;

}

void Tour::show()
{
    // TODO: write this member print the tour to standard output

   Node* currentNode = head;
   cout << currentNode->point << " " << endl;

   currentNode = currentNode->next;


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

    int x1 = currentNode->point.x;
    int y1 = currentNode->point.y;

    currentNode = currentNode->next;

    while (currentNode != head )
        {
        scene->addLine(x1, y1, currentNode->point.x, currentNode->point.y);
        x1 = currentNode->point.x;
        y1 = currentNode->point.y;
        currentNode = currentNode->next;
        }
    scene->addLine(x1, y1, head->point.x, head->point.y);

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
    double x1 = currentNode->point.x;
    double y1 = currentNode->point.y;

    currentNode = currentNode->next;

    for(int i =0; i < this->size();i++){
        result += pow(pow((currentNode->point.x - x1 ),2) + pow(currentNode->point.y - y1 , 2 ) ,0.5) ;



//        result += (abs(x1 - currentNode->point.x) + abs(y1 -  currentNode->point.y)) ;
        x1 = currentNode->point.x;
        y1 = currentNode->point.y;
        currentNode = currentNode->next;
        }
    return result;
}

void Tour::insertNearest(Point p)
{
    // TODO: write this member insert p using nearest neighbor heuristic


    Node* nearestNode;

double nearestDistance = pow(pow((p.x - head->point.x),2) + pow(p.y- head->point.y,2),0.5) ;

    Node* currentNode = head;

    double x1 = currentNode->point.x;
    double y1 = currentNode->point.y;


    currentNode = currentNode->next;
cout << nearestDistance <<" nearestDistance 1 " <<endl;

    while (currentNode != head )
        {


       double distance = pow(pow((p.x - x1 ),2) + pow(p.y - y1 , 2 ) ,0.5) ;

       x1 = currentNode->point.x;
       y1 = currentNode->point.y;
       cout << distance <<" distance " <<endl;
        if( distance < nearestDistance){
        nearestDistance = distance;
        nearestNode = currentNode;
        }

            currentNode = currentNode->next;

        }

    cout << nearestDistance <<" nearestDistance 2 " <<endl;
cout << nearestNode->point << " air"<< endl;



}

void Tour::insertSmallest(Point p)
{
    // TODO: write this member insert p using smallest increase heuristic
}

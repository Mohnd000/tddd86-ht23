// This is the .cpp file you will edit and turn in.
// We have provided a skeleton for you,
// but you must finish it as described in the spec.
// Also remove these comments here and add your own.
// TODO: remove this comment header

#include <iostream>
#include "Tour.h"
#include "Node.h"
#include "Point.h"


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
pA = new Node(a,pB);

pD->next = pA;


//    cout << pA << " A"<< endl;
//     cout << pB << " B"<< endl;
//      cout << pC << " C"<< endl;
//       cout << pD << " D"<< endl;





}

Tour::~Tour()
{
    // TODO: write this member free all memory used by list nodes
}

void Tour::show()
{
    // TODO: write this member print the tour to standard output



    //cout << currentNode->next << endl;

   // currentNode = currentNode->next;


   Node* currentNode = pA;

   for (int i = 0; i < 4; i++)
       {
           cout << currentNode->point << " " << (i == 0 ? "A" : (i == 1 ? "B" : (i == 2 ? "C" : "D"))) << endl;
           Node* temp = currentNode;
           currentNode = currentNode->next;
           delete temp;
       }







          // Iterera genom alla noder i turen
//          for (int i = 0; i < 4; i++)
//          {
//              cout << *currentNode << " " << (i == 0 ? "A" : (i == 1 ? "B" : (i == 2 ? "C" : "D"))) << endl;
//              currentNode = currentNode->next; // Flytta till nästa nod
//          }











    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//    cout << a << "  tt " << endl;
//    // Node bs = this->operator=(*this);
//    // Node bs = this->operator=(*this);
//    void* bs = ((void*) this);
//    cout << bs << " bs " << endl;
//   // cout << bs << endl ;
//    Tour t = this->operator=(* this );
//    this->operator=(this->operator=(*this));

//    Node* ptr;

////      do {
////         cout<<ptr->data <<" ";
////         ptr = ptr->next;
////      } while(ptr != head);

//cout << ptr << "  head" <<  endl;




}

void Tour::draw(QGraphicsScene *scene)
{
    // TODO: write this member draw the tour on scene
}

int Tour::size()
{
    // TODO: write this member number of points on tour
}

double Tour::distance()
{
    // TODO: write this member return the total distance of the tour
}

void Tour::insertNearest(Point p)
{
    // TODO: write this member insert p using nearest neighbor heuristic
}

void Tour::insertSmallest(Point p)
{
    // TODO: write this member insert p using smallest increase heuristic
}

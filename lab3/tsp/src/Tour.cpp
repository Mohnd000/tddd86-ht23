/*
 * This code is about solving the infamous travels sales problem using linked lists.
 *
 * /albal207
 * /mohal172
*/

#include <iostream>
#include "Tour.h"
#include "Node.h"
#include "Point.h"
#include <cmath>
using namespace std;

/*
 * Empty function dedicated to creating the tour,
 * however tour is defined in the headers file (Tour.h)
*/
Tour::Tour(){}

/*
 * A destructor that makes sure that everything is deleted
 * afte closing the program
*/
Tour::~Tour()
{
        Node* currentNode = head;
        Node* temp = nullptr;

        if(currentNode != nullptr){
        do
            {
                temp = currentNode->next;
                delete currentNode;
                currentNode = temp;
            }
        while (currentNode != head );
        }
}

/*
 * A function that prints the position of all nodes in the tour
*/
void Tour::show(){
   Node* currentNode = head;

   if (currentNode != nullptr){
       cout << currentNode->point << " " << endl;
       currentNode = currentNode->next;
   }
   while (currentNode != head ){
       cout << currentNode->point << " " << endl;
       currentNode = currentNode->next;
   }
}

/*
 * A function that draws the tour, by drawing lines between the nodes
*/
void Tour::draw(QGraphicsScene *scene){
    Node* currentNode = head;
    int xPos;
    int yPos;

    //Check if the linked list is not empty
    //If so, it saves the coordinates of the point saved in the node
    if (currentNode != nullptr){
        xPos = currentNode->point.x;
        yPos = currentNode->point.y;
        currentNode = currentNode->next;

        //Runs through the linked lis, and draws every point.
        while (currentNode != head ){
            scene->addLine(xPos, yPos, currentNode->point.x, currentNode->point.y);
            xPos = currentNode->point.x;
            yPos = currentNode->point.y;
            currentNode = currentNode->next;
        }
        scene->addLine(xPos, yPos, head->point.x, head->point.y);
    }
}


/*
 * Calculate how many nodes there is in the tour
*/
int Tour::size(){

    int tourSize = 0;
    Node* currentNode = head;

    if(currentNode==nullptr){
        return tourSize;
    }

    tourSize++;
    currentNode = currentNode->next;
    while (currentNode != head ){
        currentNode = currentNode->next;
        tourSize++;
    }
    return tourSize;
}


/*
 * Calculate the length of the tour
*/
double Tour::distance(){
    double result = 0;
    Node* currentNode = head;

    if (head != nullptr){
        double xPos = currentNode->point.x;
        double yPos = currentNode->point.y;
        currentNode = currentNode->next;

        for(int i =0; i < this->size();i++){
            result += currentNode->point.distanceTo(currentNode->next->point);
            xPos = currentNode->point.x;
            yPos = currentNode->point.y;
            currentNode = currentNode->next;
        }
    }
    return result;
}


/*
 * This function inserts the input point P to the nearest point in the tour.
*/
void Tour::insertNearest(Point p){
    Node* nearestNode;
    Node* currentNode = head;

    double nearestDistance ;
    double xPos;
    double yPos;

    // Tests if head (the top of the linked list) is null.
    // If it is not null, then we take the closest distance between head and the input point (p)
    if (head != nullptr){
        nearestDistance = p.distanceTo(head->point);
        nearestNode = currentNode;
        currentNode = currentNode->next;
        xPos = currentNode->point.x;
        yPos = currentNode->point.y;
    }

    //Starts by taking the distance between the input point and all points on the tour
    while (currentNode != head ){
        double distance = p.distanceTo(currentNode->point);

        // Update the nearest distance and the nearest node.
        if( distance < nearestDistance){
            nearestDistance = distance;
            nearestNode = currentNode;
        }

        //Take a new node
        currentNode = currentNode->next;
        xPos = currentNode->point.x;
        yPos = currentNode->point.y;
    }

    // If head is empty, create a head from the input point and let it point to itself.
    // OTHERWISE create a completely new node from the entered point and place it after the nearest node.
    if(head == nullptr){
        head = new Node(p,nullptr);
        head->next = head;
    }else{
        Node* pN = new Node(p,nearestNode->next);
        nearestNode->next = pN;
    }
}

/*
 * This function inserts the input point P based on the length of the tour.
 * It chooses the smallest length possible.
*/
void Tour::insertSmallest(Point p){
    Node* nearestNode;
    Node* currentNode = head;

    double firstDistance;
    double secondDistance;
    double thirdDistance;
    double tourLength;

    if(head == nullptr){
        head = new Node(p,nullptr);
        head->next = head;
        return;
    }

    // Calculate the distance between the input p and the currentNodes position
    firstDistance = p.distanceTo(currentNode->point);

    // Calculate the distance between the input p and the next currentNodes position
    secondDistance = p.distanceTo(currentNode->next->point);

    // Calculate the distance between the currentNodes position and the next currentNodes position
    thirdDistance = currentNode->point.distanceTo(currentNode->next->point);

    // Calculate the triangleLength between the currentNodes position to p and to the next currentNodes position
    // then deletes the thirdDistance
    double triangleLength =  secondDistance + firstDistance - thirdDistance;

    nearestNode = currentNode;
    currentNode = currentNode->next;

    // Calculate every possible combination of the triangleLength.
    while (currentNode != head ){
        firstDistance  = p.distanceTo(currentNode->point);
        secondDistance = p.distanceTo(currentNode->next->point);
        thirdDistance = currentNode->point.distanceTo(currentNode->next->point);
        tourLength = secondDistance + firstDistance - thirdDistance ;

        // Updates to the smallest triangleLength and the nearest node.
        if( tourLength < triangleLength){
            triangleLength = tourLength;
            nearestNode = currentNode;
        }
        currentNode = currentNode->next;
    }

    Node* pN = new Node(p,nearestNode->next);
    nearestNode->next = pN;

}

/*
 *  The implements of the MyPriorityQueue data structure.
 */

//mohal172
//albal207

#ifndef MY_PRIORITY_QUEUE_H
#define MY_PRIORITY_QUEUE_H

#include "MyVector.h"
#include "MyException.h"
#include "math.h"
#include "Event.h"


template <typename T, typename C>
class MyPriorityQueue
{
    MyVector<T> vector_array;
    C strictly_larger_operator;

public:
    MyPriorityQueue();
    ~MyPriorityQueue();
    void push(const T& t);
    T top()const;
    void pop();
    bool empty()const;
    unsigned size() const;

private:

    int balanseFactor;
    void popRecursive(unsigned pos);
    unsigned numberOfElements;

    MyVector<T> nodes;
    C cmp;

};

/*
 * MyPriorityQueue creates an empty priorityQueue.
*/
template <typename T, typename C>
MyPriorityQueue<T,C>::MyPriorityQueue(){
   numberOfElements = 0;
}

/*
 * MyPriorityQueue clears the Vector used in the Queue.
*/
template <typename T, typename C>
MyPriorityQueue<T,C>::~MyPriorityQueue(){
    nodes.clear();
}

/*
 * push adds an element to the vector in the right place.
*/
template <typename T, typename C>
void MyPriorityQueue<T,C>::push(const T& t)

{
    nodes.push_back(t);
    if(numberOfElements != 0){
        unsigned N = round((numberOfElements-1)/2);
        unsigned nT =  numberOfElements;

        // As long as the parent is bigger than the given element, swap there places.
        while(cmp(nodes[N],nodes[nT])){

            swap(nodes[N],nodes[nT]);
            if(N==0){
                numberOfElements++;
                return;}
            nT=N;
            N = round((N-1)/2);
        }
    }
    numberOfElements++;
}

/*
 * top returns the first element of the Queue.
*/
template <typename T, typename C>
T MyPriorityQueue<T,C>::top()const{

    if(!nodes.empty())return nodes[0];
}

/*
 * pop removes the first element of the queue and reorder the queue.
*/
template <typename T, typename C>
void MyPriorityQueue<T,C>::pop(){
    swap(nodes[0],nodes[numberOfElements-1]);
    nodes.pop_back();
    numberOfElements--;
    unsigned N = 0;
    unsigned childLeft = 2*N + 1;
    unsigned childRight = 2*(N + 1);

    // if there isn't a right child for the parent, make childRight equal to childLeft
    if(childRight >= numberOfElements){
        childRight = childLeft;

    }

    if (childLeft<numberOfElements){

        // As long as there is a child that is smaller than the parent, swap thier places to the right place
        while(cmp(nodes[N],nodes[childLeft]) or cmp(nodes[N],nodes[childRight])){
            if(cmp(nodes[childLeft],nodes[childRight])){
                swap(nodes[childRight],nodes[N]);
                N = childRight;
                childLeft = 2*N + 1;
                childRight = 2*(N + 1);
            }else{
                 swap(nodes[childLeft],nodes[N]);
                 N = childLeft;
                 childLeft = 2*N + 1;
                 childRight = 2*(N + 1);

            }
            if(childLeft >= numberOfElements)return;
            else if(childRight >= numberOfElements){
                if(cmp(nodes[N],nodes[childLeft])){
                    swap(nodes[childLeft],nodes[N]);
                }
                return;
            }
        }
    }
}

/*
 * empty checks if the queue is empty or not.
*/
template <typename T, typename C>
bool MyPriorityQueue<T,C>::empty()const{

    return nodes.empty();
}

/*
 * size returns the size of the queue
*/
template <typename T, typename C>
unsigned MyPriorityQueue<T,C>::size()const{

    return numberOfElements;
}

#endif // MY_PRIORITY_QUEUE_H

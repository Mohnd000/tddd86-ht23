// This is the second .h file you will edit
// We have provided a skeleton for you,
// but you must finish it as described in the spec.
// Also remove these comments here and add your own, as well as on the members.
// TODO: remove this comment header

#ifndef MY_PRIORITY_QUEUE_H
#define MY_PRIORITY_QUEUE_H

#include "MyVector.h"
#include "MyException.h"
#include "math.h"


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
    // Other private members?

    int balanseFactor;

    unsigned height;
    unsigned treeCapasity;
    unsigned numberOfElements;

   // T* event;
    //C* cmp;
    MyVector<T> nodes;
    //C* <T* eventLeft , T* enevtRight> comparator;
    //C (*cmp)( T const &, T const &);
    C cmp;

};

template <typename T, typename C>
MyPriorityQueue<T,C>::MyPriorityQueue()

  //  :cmp(C())
{


   numberOfElements = 0;
   //cmp = new C();


    //treeCapasity = 1;
    //height = 0;
    //nodes = new MyVector<T*>[treeCapasity];
    //parentNode = new T[treeCapasity];

}

template <typename T, typename C>
MyPriorityQueue<T,C>::~MyPriorityQueue(){
   // if(!nodes.empty()) delete [] nodes;

    nodes.clear();
}

template <typename T, typename C>
void MyPriorityQueue<T,C>::push(const T& t)

{
   // cout << "nodes[0]before: " << t->eventTime << endl;


    nodes.push_back(t);

    //cout << "nodes[0]: " << nodes[0]->eventTime << endl;


    //cout << "second: " << numberOfElements << endl;

    if(numberOfElements != 0){

        unsigned N = round((numberOfElements-1)/2);
       // T newNode = t;
        unsigned nT =  numberOfElements;

      //  cout << nodes[N]->eventTime<< "   "<<t->eventTime << endl;


        while(cmp(nodes[N],nodes[nT])){
            // cout << "nodes[0]: " << nodes[0]->eventTime << endl;
            //cout << "nodes[1]: " << nodes[1]->eventTime << endl;
            //cout << "finally" << endl;
            //T currNode = nodes[N];
            //nodes[N] = nodes[nT];
            //nodes[nT] = currNode;

            // cout << "N beforee: " << N << endl;
            swap(nodes[N],nodes[nT]);
            if(N==0)break;
            nT=N;
            N = round((N-1)/2);
          //  cout << "N: " << N << endl;

        }
    }
    numberOfElements++;
}

template <typename T, typename C>
T MyPriorityQueue<T,C>::top()const{
   // cout << nodes[0] << endl;
   // cout << nextEvent->eventTime << endl;

    if(!nodes.empty())return nodes[0];
}

template <typename T, typename C>
void MyPriorityQueue<T,C>::pop(){
    swap(nodes[0],nodes[numberOfElements-1]);
    nodes.pop_back();
    numberOfElements--;
    unsigned N = 0;
    unsigned childLeft = 2*N + 1;
    unsigned childRight = 2*(N + 1);

    if(childRight >= numberOfElements){
        childRight = childLeft;

    }

    if (childLeft<numberOfElements){
    //cout << "finally" << endl;
    while(cmp(nodes[N],nodes[childLeft]) or cmp(nodes[N],nodes[childRight])){


            if(cmp(nodes[childLeft],nodes[childRight])){
               // cout << "finally" << endl;
                swap(nodes[childRight],nodes[N]);
                N = childRight;
                childLeft = 2*N + 1;
                childRight = 2*(N + 1);
            }else{
               // cout << "finally else" << endl;
                 swap(nodes[childLeft],nodes[N]);
                 N = childLeft;
                 childLeft = 2*N + 1;
                 childRight = 2*(N + 1);

            }
            if(childLeft >= numberOfElements)break;
            else if(childRight >= numberOfElements){
                //N = round((N-1)/2);
                //childLeft = 2*N + 1;
                if(cmp(nodes[N],nodes[childLeft])){
                    swap(nodes[childLeft],nodes[N]);



                }
                break;

            }

    }}





}

template <typename T, typename C>
bool MyPriorityQueue<T,C>::empty()const{


    return nodes.empty();
}

template <typename T, typename C>
unsigned MyPriorityQueue<T,C>::size()const{
    cout << " blaaaaaaaaaaaaaaaaaa" << endl;
    return numberOfElements;
}

#endif // MY_PRIORITY_QUEUE_H

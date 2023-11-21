// This class implements a MyVector, which stores values.
//albal207
//mohal172

#ifndef MY_VECTOR_H
#define MY_VECTOR_H
#include "MyException.h"
#include <iostream>
#include "math.h"

template <typename T>
class MyVector
{

public:
    MyVector();
    ~MyVector();
    MyVector(const MyVector& other);
    MyVector& operator =(const MyVector& other);
    void push_back(const T&);
    void pop_back();
    T& operator[](unsigned i);
    const T& operator[](unsigned i)const;
    bool empty()const;
    T* begin();
    T* end();
    void clear();
    unsigned size()const;

private:
    // private elements that will be used in creating MyVector.

    T* storage;
    unsigned capacity;
    unsigned numberOfElements;

    void deepCopy(const MyVector& other);
};


/*
 * MyVector constructor initializes a new empty list with capacity 1.
 */

template<typename T>
MyVector<T>::MyVector(){
    numberOfElements = 0;
    capacity = 1;
    storage = new T[capacity];
}

/*
 * MyVector destructor frees all dynamically allocated memory.
 */

template<typename T>
MyVector<T>::~MyVector(){

    if (storage != NULL) delete[] storage;
}

/*
 * MyVector constructor results in a copy of other. The copy should have its own array included
 * same contents as others array.
 */
template<typename T>
MyVector<T>::MyVector(const MyVector& other){
    deepCopy(other);
}

/*
 * deepCopy has the implemented algorithm used for copying a vector from other. O(N)
 */

template<typename T>
void MyVector<T>::deepCopy(const MyVector& other){
    capacity = other.capacity;
    numberOfElements=other.numberOfElements;
    storage = new T[capacity];
    for (unsigned i=0; i<numberOfElements;i++){
        storage[i]=other.storage[i];
    }
}

/*
 * operator= assigns a copy of other. Frees the old array,
 * then create your own array which is a copyof the other.
 */

template<typename T>
MyVector<T>& MyVector<T>::operator =(const MyVector& other){
    if (this != &other) {
        if (storage != NULL) delete[] storage;
        deepCopy(other);
    }
    return *this;
}


/*
 * push_back appends the element to the end of the list.
 * This has O(1) amortized complexity.
 */

template<typename T>
void MyVector<T>::push_back(const T& e){

    //Checks if the list is full
    if(numberOfElements==capacity){
        //Double the capacity
        capacity *=2; // for O(N) amortized complexity, I'll instead add 1 to the capacity.
        //Creates a new storage with the updated capacity.
        T*updatedStorage = new T[capacity];
        //Copy all the elements from the old storage to the updatedStorage.
        for (unsigned i =0;i<numberOfElements;i++){
            updatedStorage[i]=storage[i];
        }
        //add the element to the end of the list
        updatedStorage[numberOfElements] = e;
        //free storage from dynamically allocated memory and let storage point to the new updatedStorage.
        if (storage != NULL) delete[] storage;
        storage =updatedStorage;
        numberOfElements++;
    }else{
        //If list is nor full, jus add the element to the end of the list.
        storage[numberOfElements]=e;
        numberOfElements++;
    }
}

/*
 * pop_back removes the last element from the list.
 */
template<typename T>
void MyVector<T>::pop_back(){
    numberOfElements--;
    storage[numberOfElements]=NULL;
}

/*
 * operator[] return a reference to the element located at the 0-based index
 * in the list. Assume i are valid.
 */
template<typename T>
T& MyVector<T>::operator[](unsigned i){
    return storage[i];
}

/*
 * operator[] return a (const) reference to the element located at the 0-based index
 * in the list. Assume i are valid.
 */
template<typename T>
const T& MyVector<T>::operator[](unsigned i)const{
    return storage[i];
}

/*
 * Check if the list is empty.
 */
template<typename T>
bool MyVector<T>::empty()const{
    return numberOfElements == 0;
}

/*
 * free all dynamically allocated memory used by storge and create one
 * new empty list with capacity 1.
 */
template<typename T>
void MyVector<T>::clear(){
    if (storage != NULL) delete [] storage;
    numberOfElements = 0;
    capacity = 1;
    storage = new T[capacity];
}

/*
 * Returns how many elements there are in the list
 */
template<typename T>
unsigned MyVector<T>::size()const{
    return numberOfElements;
}

/*
 * Return a pointer to start of the list
 */
template<typename T>
T* MyVector<T>::begin(){
    return storage;
}

/*
 * Return a pointer to an element that is "after the last element in the list".
 */
template<typename T>
T* MyVector<T>::end(){
    return &storage[numberOfElements];
}

#endif // MY_VECTOR_H

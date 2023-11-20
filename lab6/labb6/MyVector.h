// This is the first .h file you will edit

// We have provided a skeleton for you,

// but you must finish it as described in the spec.

// Also remove these comments here and add your own, as well as on the members.

// TODO: remove this comment header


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

//    numberOfElements=capacity += 1;

//    storage = new T[other];

private:

    T* storage;

    unsigned capacity;

    unsigned numberOfElements;

    void deepCopy(const MyVector& other);






};


template<typename T>

MyVector<T>::MyVector(){

    numberOfElements = 0;

    capacity = 1;

    storage = new T[capacity];

   // storage = NULL;

}


template<typename T>

MyVector<T>::~MyVector(){

    if (storage != NULL) delete[] storage;

}


template<typename T>

MyVector<T>::MyVector(const MyVector& other){

    deepCopy(other);

}


template<typename T>

void MyVector<T>::deepCopy(const MyVector& other){

    if (storage != NULL) delete[] storage;


    capacity = other.capacity;

    numberOfElements=other.numberOfElements;

    storage = new T[capacity];


    //unsigned???

    for (unsigned i=0; i<numberOfElements;i++){

        storage[i]=other.storage[i];

    }

}


template<typename T>

MyVector<T>& MyVector<T>::operator =(const MyVector& other){

    //Hanterar fallet när det = anv

    if (this != &other) {

       deepCopy(other);

    }

    return *this;

}


template<typename T>

void MyVector<T>::push_back(const T& e){

    if(numberOfElements==capacity){

        capacity *=2;

        T*updatedStorage = new T[capacity];

        for (unsigned i =0;i<numberOfElements;i++){

            updatedStorage[i]=storage[i];

        }

        updatedStorage[numberOfElements] = e;


        if (storage != NULL) delete[] storage;

        storage =updatedStorage;

        numberOfElements++;

    }else{

        storage[numberOfElements]=e;

        numberOfElements++;

    }


}


template<typename T>

void MyVector<T>::pop_back(){

    if (numberOfElements>0){

        numberOfElements--;

        if (numberOfElements <= round(capacity/2)){

            capacity /=2;

            capacity = round(capacity);

            T*updatedStorage = new T[capacity];

            for (unsigned i =0; i <numberOfElements;i++){

                 updatedStorage[i]=storage[i];

            }

            if (storage != NULL) delete[] storage;

            storage =updatedStorage;

        }else{

            storage[numberOfElements]=NULL;


        }

    }

}


template<typename T>

T& MyVector<T>::operator[](unsigned i){

    return storage[i];

}


template<typename T>

const T& MyVector<T>::operator[](unsigned i)const{

    return storage[i];

}


template<typename T>

bool MyVector<T>::empty()const{

    return numberOfElements == 0;

}


template<typename T>

void MyVector<T>::clear(){

    if (storage != NULL) delete [] storage;

    numberOfElements = 0;

    capacity = 1;

    storage = new T[capacity];

}


template<typename T>

unsigned MyVector<T>::size()const{

    return numberOfElements;

}


template<typename T>

T* MyVector<T>::begin(){

    return storage;


}


template<typename T>

T* MyVector<T>::end(){

    storage + numberOfElements+1;

    return storage;

}


#endif // MY_VECTOR_H

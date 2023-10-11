/*
 * Headers file of tour that contains a class of all the functions in tour.cpp
 *
 * /albal207
 * /mohal172
*/

#ifndef TOUR_H
#define TOUR_H

#include "Node.h"
#include "Point.h"

class Tour {

public:

    Tour();
    ~Tour();
    void show();
    void draw(QGraphicsScene* scene);
    int size();
    double distance();
    void insertNearest(Point p);
    void insertSmallest(Point p);

private:

    // The head node
    Node* head = nullptr;
};

#endif // TOUR_H

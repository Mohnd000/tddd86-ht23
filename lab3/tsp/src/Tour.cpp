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

}

Tour::~Tour()
{
    // TODO: write this member free all memory used by list nodes
}

void Tour::show()
{
    // TODO: write this member print the tour to standard output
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

/**
 * Copyright (C) David Wolfe, 1999.  All rights reserved.
 * Ported to Qt and adapted for TDDD86, 2015.
 */

#include "Junk.h"
#include "constants.h"




void Junk::draw(QGraphicsScene *scene) const {
    Point corner = asPoint();
    scene->addEllipse(QRectF(corner.x * UNIT_WIDTH, corner.y * UNIT_HEIGHT,
                             JUNK_RADIUS, JUNK_RADIUS), QPen(), QBrush(JUNK_COLOR));
}

///////////////////////////////// detta la vi

void Junk::moveTowards(const Point& p) {
//    if (x > p.x) x--;
//    if (x < p.x) x++;
//    if (y > p.y) y--;
//    if (y < p.y) y++;
//    checkBounds();
}

bool Junk::isAlive() const{
    return isToBeJunked();
}

void Junk::doCrash(){


}

bool Junk::isToBeJunked() const{
    return false;
}

 Junk* Junk::clone() const
    {
        return new Junk(*this);
    }

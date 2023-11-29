/*
 * This file contains a sortering algorithem, it's very similiar to brute with a few differnces

*/

//mohal172
//albal207

#include <QApplication>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <chrono>
#include "Point.h"
#include "map"

// constants
static const int SCENE_WIDTH = 512;
static const int SCENE_HEIGHT = 512;

void render_points(QGraphicsScene* scene, const vector<Point>& points) {
    for(const auto& point : points) {
        point.draw(scene);
    }
}

void render_line(QGraphicsScene* scene, const Point& p1, const Point& p2) {
    p1.lineTo(scene, p2);
}

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    // open file
    string filename = "input12800.txt";
    ifstream input;
    input.open(filename);

    // the vector of points
    vector<Point> points;
    map<double,vector<Point>> pointsSlope;

    // read points from file
    int N;
    double x;
    double y;

    double slope;
    input >> N;

    for (int i = 0; i < N; ++i) {
        input >> x >> y;
        points.push_back(Point(x, y));
    }
    input.close();

    // setup graphical window
    QGraphicsView *view = new QGraphicsView();
    QGraphicsScene *scene = new QGraphicsScene(0, 0, SCENE_WIDTH, SCENE_HEIGHT);
    view->setScene(scene);
    // draw points to screen all at once
    render_points(scene, points);
    view->scale(1, -1); //screen y-axis is inverted
    view->resize(view->sizeHint());
    view->setWindowTitle("Brute Force Pattern Recognition");
    view->show();


    auto begin = chrono::high_resolution_clock::now();
    map<double,vector<Point>>::iterator it;

    // This part is our code
    // We begin with a tow for loops throug points
    // so we can calculate the slope of every point and a spefied point
    for (int i = 0 ; i < N ; ++i) {
        for (int j = i+1 ; j < N ; ++j) {

            // Calculate the slope of tow points
            slope = points.at(i).slopeTo(points.at(j));

            // if the calculated slope is not in the map
            // then add it to the map with a vector the contatins the points that has the same slope
            // else if there is already the same slope in map just update the vector
            if(pointsSlope.count(slope) == 0){
                pointsSlope[slope] = vector<Point>();
                pointsSlope[slope].push_back(points.at(i));
            }
            pointsSlope[slope].push_back(points.at(j));
        }

        // render the points in each vector that contains more than 3 points
        for (it = pointsSlope.begin(); it != pointsSlope.end(); it++){
            if(it->second.size() >= 4){
                for(const auto& point : it->second){
                    render_line(scene, points.at(i), point);
                    a.processEvents(); // show rendered line
                }
            }
        }
        pointsSlope.clear();
    }

    auto end = chrono::high_resolution_clock::now();
    cout << "Computing line segments took "
         << std::chrono::duration_cast<chrono::milliseconds>(end - begin).count()
         << " milliseconds." << endl;

    return a.exec(); // start Qt event loop
}

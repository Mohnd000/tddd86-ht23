/*
 * TDDD86 TSP
 * This client program uses your Tour class and contains the 'main'
 * function to open the input file and set up the program's primitive GUI.
 */

#include <QApplication>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <chrono>
#include <thread>
#include <fstream>
#include <iostream>
#include <iomanip>
#include "Point.h"
#include "Tour.h"




int main(int argc, char *argv[]) {

    QApplication a(argc, argv);

    string filename = "tsp10.txt";
    ifstream input;
    input.open(filename);

    // get dimensions
    int width;
    int height;
    input >> width;
    input >> height;

    // setup graphical window
    QGraphicsView *view = new QGraphicsView();
    QGraphicsScene *scene = new QGraphicsScene();
    view->setScene(scene);
    view->scale(1, -1); //screen y-axis is inverted
    view->setSceneRect(0, 0, width, height);
    view->show();


    Point aa(100.0, 100.0);
    Point bb(500.0, 100.0);
    Point cc(500.0, 500.0);
    Point dd(100.0, 500.0);





    Point aaa(110.0, 225.0);
    Point b(161.0, 280.0);
    Point c(325.0, 554.0);
    Point d(490.0, 285.0);
    Point e(157.0, 443.0);
    Point f(283.0, 379.0);
    Point g(397.0, 566.0);
    Point h(306.0, 360.0);
    Point i(343.0, 110.0);
    Point j(552.0, 199.0);






    // run insertion heuristic
    Tour tour = Tour( aaa,b,c,d,e,f,g,h,i,j);
    double x;
    double y;
    while (input >> x >> y) {
        Point p(x, y);
        tour.insertSmallest(p);
        //uncomment the 4 lines below to animate
//        tour.draw(scene);
//        std::chrono::milliseconds dura(50);
//        std::this_thread::sleep_for(dura);
//        a.processEvents();
    }
    input.close();

    // print tour to standard output
    cout << "Tour distance: " << std::fixed << std::setprecision(4)
         << std::showpoint << tour.distance() << endl;
    cout << "Number of points: " << tour.size() << endl;
    tour.show();

    // draw tour
    tour.draw(scene);
    return a.exec(); // start Qt event loop
}





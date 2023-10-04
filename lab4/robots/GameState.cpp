/**
 * Copyright (C) David Wolfe, 1999.  All rights reserved.
 * Ported to Qt and adapted for TDDD86, 2015.
 * Updated for TDDD86, 2021.
 */

#include "GameState.h"
#include "utilities.h"
#include "constants.h"
#include <iostream>
using namespace std;

GameState::GameState(int numberOfRobots) {

    cout << " GameState" << endl;

   for(int i = 0; i < numberOfRobots; i++)
   {
        Unit* unit = new Robot();
        cout << unit << " game first" << endl;
        while(!isEmpty(*unit))
        {
            cout << unit << " Game "<< endl;
            cout <<unit << "  deleted " << endl;
            delete unit;
            unit = new Robot();
        }
        units.push_back(unit);
    }
    cout << endl;
    teleportHero();
}


GameState::GameState(const GameState &gameState)
{
    cout << " Copy constructor " << endl;
    for(Unit* unit: gameState.units)
    {
        Unit* copyUnit = unit->clone();
        units.push_back(copyUnit);
    }
}

GameState::~GameState()
{
    cout << " destructor " << endl;
    for(Unit* unit: units)
    {
        delete unit;
    }
}

GameState& GameState::operator=(const GameState &gameState)
{
    cout << " operator " << endl;
    for(Unit* unit: units)
    {
        delete unit;
    }

    units.clear();

    for(Unit* unit: gameState.units)
    {
        Unit* copyUnit = unit->clone();
        units.push_back(copyUnit);
    }
return *this;
}

//vector<Unit*> GameState::copyUnits(){
//     for(const Unit* unit: units){
//         Unit* copyUnit = unit->clone();
//         copyUnitss.push_back(copyUnit);
//     }
//cout << copyUnitss.size()<< endl;
//    return copyUnitss;
//}

void GameState::draw(QGraphicsScene *scene) const {
    scene->clear();
    hero.draw(scene);
//    for (const Robot& robot: robots)
//        robot.draw(scene);
//    for (const Junk& junk: junks)
//        junk.draw(scene);

    ////////// detta la vi till
    for (const Unit* unit: units){
             unit->draw(scene);
         }
     }

     void GameState::teleportHero() {
         do hero.teleport();
         while (!isEmpty(hero));
     }

     void GameState::moveRobots() {
     //    for(Robot& robot: robots)
     //        robot.moveTowards(hero.asPoint());

         //////////7 detta la vi till
         for(Unit* unit: units)
             unit->moveTowards(hero.asPoint());

     }

     void GameState::updateCrashes() {
     //    for(unsigned i=0; i < robots.size(); ++i){
     //        for(unsigned j=0; j < junks.size(); ++j){
     //            if(robots[i].at(junks[j])){
     //                robots[i].doCrash();
     //            }
     //        }


     //        for(unsigned o=i+1; o < robots.size(); ++o){
     //            if(robots[i].at(robots[o])){
     //                robots[i].doCrash();
     //                robots[o].doCrash();
     //            }
     //        }
     //    }
         //GameState& operator=(const GameState& gameState);

         for(unsigned i=0; i < units.size(); ++i){
      for(unsigned j=0; j < units.size(); ++j){

             if(units[i]->at(*units[j]) & units[j]->isToBeJunked()){
                      units[i]->doCrash();
                   }}

             for(unsigned o=i+1; o < units.size(); ++o){
                 if(units[i]->at(*units[o])){
                     units[i]->doCrash();
                     units[o]->doCrash();
                 }
             }
         }

     }

     int GameState::countToBeJunked()const{
     //    int numberDestroyed =0;
     //    for(unsigned i=0; i < robots.size(); ++i)
     //        if(robots[i].isToBeJunked())
     //            numberDestroyed++;
     //    return numberDestroyed;


         ///////// detta la vi


         int numberDestroyed =0;
         for(unsigned i=0; i < units.size(); ++i)
             if(units[i]->isToBeJunked())
                 numberDestroyed++;
         return numberDestroyed;
     }

     void GameState::junkTheCrashed(){
     //    for(unsigned i=0; i < robots.size(); ++i){
     //        if (robots[i].isToBeJunked()) {
     //            junks.push_back(Junk(robots[i].asPoint()));
     //            robots[i] = robots[robots.size()-1];
     //            robots.pop_back();
     //        }
     //    }

         for(unsigned i=0; i < units.size(); ++i){
             if (units[i]->isToBeJunked()) {

                 // Junk(units[i].asPoint());
                 units[i] = new Junk(units[i]->asPoint());
                 //units.push_back(Junk(units[i].asPoint()));
                // units[i] = units[units.size()-1];
                 //units.pop_back();
             }
         }


     }

     bool GameState::someRobotsAlive() const {
     //    for(unsigned i=0; i < robots.size(); ++i)
     //        if(robots[i].isAlive())
     //            return true;
     //    return false;



         for(unsigned i=0; i < units.size(); ++i)
             if(units[i]->isAlive())
                 return true;
         return false;

     }

     bool GameState::heroDead() const {
     //    for(const Robot& robot: robots){
     //        if(hero.at(robot)){
     //            return true;
     //        }
     //    }
     //    for(const Junk& junk: junks){
     //        if(hero.at(junk)){
     //            return true;
     //        }
     //    }
     //    return false;


         for(const Unit* unit: units){
             if(hero.at(*unit)){
                 return true;
             }
         }

         return false;

     }


     void GameState::moveHeroTowards(const Point& dir) {
         hero.moveTowards(dir);
     }

     Point GameState::getHeroAsPoint() const {return hero.asPoint();}

     /*
      * Free of robots and junk
      */
     bool GameState::isEmpty(const Unit& unit) const
     {
     //    for(const Robot& robot: robots)
     //        if(robot.at(unit))
     //            return false;
     //    for(const Junk& junk: junks)
     //        if(junk.at(unit))
     //            return false;
     //    return true;

             for(const Unit* u: units)
             {
                 if(u->at(unit))
                 {
                     return false;
                 }
             }
             return true;


     }


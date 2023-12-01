/*
 * This file contains four algorithms that finds the
 * shortest path from a given start Node to an end node.
*/

// albal207
// mohal172
#include "costs.h"
#include "trailblazer.h"
#include "queue.h"
#include "pqueue.h"


bool allNeighboursVisted(BasicGraph& graph, Vertex* node);
vector<Vertex*> create_path( Vertex* start, Vertex* end);
using namespace std;

/*
 * Recusive DFS algorthim that returns the shortest path
*/
vector<Node *> depthFirstSearch(BasicGraph& graph, Vertex* start, Vertex* end) {

    vector<Vertex*> path;
    vector<Vertex*> unexploredNodes;
    start->visited=true;
    start->setColor(GREEN);
    path.push_back(start);

    //Iterate throgh all the edges to a given start node
    foreach (Edge * edge in graph.getEdgeSet(start)) {

        // Get the neigbour from its edge
        // And test if it's visited
        // If not, mark it as visited check if it's end
        Node *possibleNode = edge->finish;
        if(!possibleNode->visited){
            possibleNode->visited=true;
            possibleNode->setColor(GREEN);
            if (possibleNode==end){
                path.push_back(possibleNode);
                return path;
            }

            // Get the neigbours of the neigbour recursively and check if it's end
            vector<Vertex*> updatedPath=depthFirstSearch(graph,possibleNode,end);
            if (updatedPath.back()==end){
                path.insert(path.end(),updatedPath.begin(),updatedPath.end());
                graph.resetData();
                return path;
            }else{
               possibleNode->setColor(GRAY);
            }
        }else if (allNeighboursVisted(graph,start)){

            return path;
        }
    }
    return path;
}


/*
 * A functin that implemnts the breadth first search algorthim that returns the shortest path
*/
vector<Node *> breadthFirstSearch(BasicGraph& graph, Vertex* start, Vertex* end) {

    vector<Vertex*> search;
    Queue<Node *> queue;
    Node *possibleNode;
    start->visited=true;
    start->setColor(GREEN);
    search.push_back(start);
    Node *curr = start;

    //iterate, as long as current (get from the queue )node is not end.
    while (curr!=end){
        search.push_back(curr);

        //Iterate throgh all the edges to the current node
        foreach (Edge * edge in graph.getEdgeSet(curr)){

            // Get the neigbour from its edge
            // And test if it's visited
            // If not, mark it as visited, check if it's end
            possibleNode = edge->finish;
            if(!possibleNode->visited){
                queue.enqueue(possibleNode);
                possibleNode->visited=true;
                possibleNode->setColor(YELLOW);
                possibleNode->previous = curr;
            }
        }
        // Using the queue to determine which node to look at
        curr = queue.dequeue();
        curr->setColor(GREEN);
    }
    search.push_back(end);
    vector<Vertex*> path;


    path = create_path(start,end);
    graph.resetData();
    return path;
}


/*
 *  A functin that implemnts the dijkstras algorthim search that returns the shortest path
*/


//vector<Node *> depthFirstSearch(BasicGraph& graph, Vertex* start, Vertex* end){

//    if(!visited.contains(start)){
//        currentPath.push_back(start);
//        visited.add(start);
//    }
//    vector<Vertex*> path;
//    int round = 1;
//    for (Edge *edge : graph.getEdgeSet(start)){

//        if(visited.contains(end)){
//            currentPath.push_back(end);
//            path = currentPath;
//            for(const auto &node : path){
//                node->setColor(GREEN);
//            }
//            return path;
//        }
//        else if(!visited.contains(edge->finish)){
//            //cout << *edge->finish << endl;
////            visited.add(edge->finish);
////            currentPath.push_back(edge->finish);
//            depthFirstSearch(graph,edge->finish,end);
//        }else if(round == graph.getEdgeSet(start).size()){


//            currentPath.pop_back();
//            //currentPath.push_back(start);
//            //currentPath.push_back(edge->start);
//        }start->setColor(GRAY);
//        round++;
//    }

vector<Node *> dijkstrasAlgorithm(BasicGraph& graph, Vertex* start, Vertex* end) {

    PriorityQueue<Vertex*> pQueue;
    vector<Vertex*> search;
    Node *possibleNode;
    start->visited=true;
    start->setColor(GREEN);
    search.push_back(start);
    Node *curr = start;

    //iterate, as long as current (get from the PriorityQueue )node is not end.
    while (curr!=end){
        search.push_back(curr);

        //Iterate throgh all the edges to the current node
        foreach (Edge * edge in graph.getEdgeSet(curr)){


            // Get the neigbour from its edge
            // And test if it's visited, if not compare it's cost
            // Else, mark it as visited, check if it's end
            possibleNode = edge->finish;
            if(!possibleNode->visited){
                possibleNode->cost = (curr->cost + edge->cost);
                pQueue.enqueue(possibleNode,possibleNode->cost);
                possibleNode->visited=true;
                possibleNode->setColor(YELLOW);
                possibleNode->previous = curr;
            }else if((curr->cost + edge->cost) < possibleNode->cost){
                possibleNode->cost = (curr->cost + edge->cost);
                pQueue.enqueue(possibleNode, possibleNode->cost);
                possibleNode->previous = curr;
            }
        }

        // Using the PriorityQueue to determine which node to look at
        curr = pQueue.dequeue();
        curr->setColor(GREEN);
    }
    search.push_back(end);
    vector<Vertex*> path;

    path=create_path(start,end);
    graph.resetData();
    return path;
}


/*
 * A functin that implemnts the A* algorthim search that returns the shortest path
*/
vector<Node *> aStar(BasicGraph& graph, Vertex* start, Vertex* end) {

    PriorityQueue<Vertex*> pQueue;
    vector<Vertex*> search;
    Node *possibleNode;
    start->visited=true;
    start->setColor(GREEN);
    search.push_back(start);
    Node *curr = start;

    //iterate, as long as current (get from the PriorityQueue )node is not end.
    while (curr!=end){
        search.push_back(curr);

        //Iterate throgh all the edges to the current node
        foreach (Edge * edge in graph.getEdgeSet(curr)){

            // Get the neigbour from its edge
            // And test if it's visited, if not compare it's cost + the heuristic cost
            // Else, mark it as visited, check if it's end
            possibleNode = edge->finish;
            if(!possibleNode->visited){
                possibleNode->cost = (curr->cost + edge->cost);
                double newCost = possibleNode->cost;
                double heuristic = possibleNode->heuristic(end);
                pQueue.enqueue(possibleNode,newCost+heuristic);
                possibleNode->visited=true;
                possibleNode->setColor(YELLOW);
                possibleNode->previous = curr;
            }else if((curr->cost + edge->cost) < possibleNode->cost){
                possibleNode->cost = (curr->cost + edge->cost);
                double newCost1 = possibleNode->cost;
                double heuristic1 = possibleNode->heuristic(end);
                pQueue.enqueue(possibleNode, newCost1+heuristic1);
                possibleNode->previous = curr;
            }
        }
        // Using the PriorityQueue to determine which node to look at
        curr = pQueue.dequeue();
        curr->setColor(GREEN);
    }
    search.push_back(end);
    vector<Vertex*> path;

    path = create_path(start,end);
    graph.resetData();
    return path;
}



/*
 * A functin that recreate the path backwards from start to end
*/
vector<Vertex*> create_path( Vertex* start,  Vertex* end){

    vector<Vertex*> path;
    while(end!=start){
        path.push_back(end);
        end = end->previous;
    }
    path.push_back(start);

    return path;

}


/*
 * A functin that check if all the neighbours of a givin node is visited.
*/
bool allNeighboursVisted( BasicGraph& graph,  Vertex* node){

    bool check = true;
    foreach (Edge * edge in graph.getEdgeSet(node)){
        Node *checkNode = edge->finish;
        if (!checkNode->visited){
            check=false;
        }
    }
    return check;
}



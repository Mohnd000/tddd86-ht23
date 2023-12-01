// This is the CPP file you will edit and turn in.
// Also remove these comments here and add your own, along with
// comments on every function and on complex code sections.
// TODO: write comment header for this file; remove this comment

#include "costs.h"
#include "trailblazer.h"
#include "queue.h"
#include "pqueue.h"

// TODO: include any other headers you need; remove this comment
using namespace std;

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


vector<Node *> depthFirstSearch(BasicGraph& graph, Vertex* start, Vertex* end) {
    vector<Vertex*> path;
    vector<Vertex*> unexploredNodes;

    start->visited=true;
    start->setColor(GREEN);
    path.push_back(start);
    bool check = true;

    foreach (Edge * edge in graph.getEdgeSet(start)) {
       // unexploredEdges.push_back(edge);
        Node *possibleNode = edge->finish;
        if(!possibleNode->visited){
           // cout << "not visited node:" << *possibleNode << endl;
            possibleNode->visited=true;
            //edge->visited=true;
            possibleNode->setColor(GREEN);
            if (possibleNode==end){
                path.push_back(possibleNode);
                return path;
            }
            vector<Vertex*> updatedPath=depthFirstSearch(graph,possibleNode,end);
            if (updatedPath.back()==end){
                path.insert(path.end(),updatedPath.begin(),updatedPath.end());
                graph.resetData();
                return path;
            }else{
               possibleNode->setColor(GRAY);
              // path.pop_back();
            }
        }else {
            foreach (Edge * edge in graph.getEdgeSet(start)){
                Node *checkNode = edge->finish;
                if (!checkNode->visited){
                    check=false;
                }
            }
            if (check){
                return path;
            }
        }
    }
    return path;
}

vector<Node *> breadthFirstSearch(BasicGraph& graph, Vertex* start, Vertex* end) {

    graph.resetData();
    vector<Vertex*> search;
    Queue<Node *> queue;
    Node *possibleNode;
    start->visited=true;
    start->setColor(GREEN);
    search.push_back(start);
    Node *curr = start;
    while (curr!=end){
        search.push_back(curr);
        foreach (Edge * edge in graph.getEdgeSet(curr)){
            possibleNode = edge->finish;
            if(!possibleNode->visited){
                queue.enqueue(possibleNode);
                possibleNode->visited=true;
                possibleNode->setColor(YELLOW);
                possibleNode->previous = curr;
            }
        }
        curr = queue.dequeue();
        curr->setColor(GREEN);
    }
    search.push_back(end);
    vector<Vertex*> path;


    while(end!=start){
        path.push_back(end);
        end=end->previous;
    }
    path.push_back(start);
    return path;
}

vector<Node *> dijkstrasAlgorithm(BasicGraph& graph, Vertex* start, Vertex* end) {


    PriorityQueue<Vertex*> pQueue;
    vector<Vertex*> search;
    Node *possibleNode;
    start->visited=true;
    start->setColor(GREEN);
    search.push_back(start);
    Node *curr = start;

    while (curr!=end){
        search.push_back(curr);
        foreach (Edge * edge in graph.getEdgeSet(curr)){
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
        curr = pQueue.dequeue();
        curr->setColor(GREEN);
    }
    search.push_back(end);
    vector<Vertex*> path;

    while(end!=start){
        path.push_back(end);
        end=end->previous;
    }
    path.push_back(start);

    graph.resetData();
    return path;
}

vector<Node *> aStar(BasicGraph& graph, Vertex* start, Vertex* end) {
    // TODO: implement this function; remove these comments
    //       (The function body code provided below is just a stub that returns
    //        an empty vector so that the overall project will compile.
    //        You should remove that code and replace it with your implementation.)
    vector<Vertex*> path;
    return path;
}


#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <string>

using namespace std;

const int MAX_VERTICES = 1000;

class QueueNode {
public:
    int data;
    QueueNode* next;

    QueueNode(int value);
};

class CustomQueue {
private:
    QueueNode* frontNode;
    QueueNode* rearNode;

public:
    CustomQueue();
    ~CustomQueue();

    void enqueue(int value);
    int dequeue();
    bool isEmpty() const;
};

class AdjNode {
public:
    int destIndex;
    AdjNode* next;

    AdjNode(int idx);
};

class Graph {
private:
    string vertexNames[MAX_VERTICES];
    AdjNode* adjList[MAX_VERTICES];
    int vertexCount;

    int findVertexIndex(const string& name) const;

public:
    Graph();
    ~Graph();

    int addVertex(const string& name);
    void addEdge(const string& from, const string& to);

    int bfsShortestPath(const string& start,
                        const string& destination,
                        string path[]) const;

    void display() const;
    int getVertexCount() const;
};

#endif // GRAPH_H

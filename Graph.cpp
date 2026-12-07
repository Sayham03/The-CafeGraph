#include "../include/Graph.h"

using namespace std;


QueueNode::QueueNode(int value)
    : data(value), next(nullptr) {}

CustomQueue::CustomQueue()
    : frontNode(nullptr), rearNode(nullptr) {}

CustomQueue::~CustomQueue() {
    while (!isEmpty()) {
        dequeue();
    }
}

void CustomQueue::enqueue(int value) {
    QueueNode* newNode = new QueueNode(value);

    if (rearNode == nullptr) {
        frontNode = rearNode = newNode;
    } else {
        rearNode->next = newNode;
        rearNode = newNode;
    }
}

int CustomQueue::dequeue() {
    int value = frontNode->data;
    QueueNode* temp = frontNode;

    frontNode = frontNode->next;

    if (frontNode == nullptr) {
        rearNode = nullptr;
    }

    delete temp;
    return value;
}

bool CustomQueue::isEmpty() const {
    return frontNode == nullptr;
}

AdjNode::AdjNode(int idx)
    : destIndex(idx), next(nullptr) {}

Graph::Graph()
    : vertexCount(0) {
    for (int i = 0; i < MAX_VERTICES; i++) {
        adjList[i] = nullptr;
    }
}

Graph::~Graph() {
    for (int i = 0; i < vertexCount; i++) {
        AdjNode* current = adjList[i];

        while (current != nullptr) {
            AdjNode* temp = current;
            current = current->next;
            delete temp;
        }
    }
}

int Graph::findVertexIndex(const string& name) const {
    for (int i = 0; i < vertexCount; i++) {
        if (vertexNames[i] == name) {
            return i;
        }
    }

    return -1;
}

int Graph::addVertex(const string& name) {
    int existing = findVertexIndex(name);

    if (existing != -1) {
        return existing;
    }

    if (vertexCount >= MAX_VERTICES) {
        cerr << "Graph capacity reached; cannot add vertex \""
                  << name << "\".\n";
        return -1;
    }

    vertexNames[vertexCount] = name;
    vertexCount++;

    return vertexCount - 1;
}

void Graph::addEdge(const string& from, const string& to) {
    int fromIndex = addVertex(from);
    int toIndex = addVertex(to);

    if (fromIndex == -1 || toIndex == -1) {
        return;
    }

    AdjNode* edgeToTo = new AdjNode(toIndex);
    edgeToTo->next = adjList[fromIndex];
    adjList[fromIndex] = edgeToTo;

    AdjNode* edgeToFrom = new AdjNode(fromIndex);
    edgeToFrom->next = adjList[toIndex];
    adjList[toIndex] = edgeToFrom;
}

int Graph::bfsShortestPath(const string& start,
                           const string& destination,
                           string path[]) const {
    int startIndex = findVertexIndex(start);
    int destIndex = findVertexIndex(destination);

    if (startIndex == -1 || destIndex == -1) {
        return 0;
    }

    bool* visited = new bool[vertexCount];
    int* parent = new int[vertexCount];

    for (int i = 0; i < vertexCount; i++) {
        visited[i] = false;
        parent[i] = -1;
    }

    CustomQueue queue;
    visited[startIndex] = true;
    queue.enqueue(startIndex);

    bool found = false;

    while (!queue.isEmpty()) {
        int current = queue.dequeue();

        if (current == destIndex) {
            found = true;
            break;
        }

        AdjNode* neighbor = adjList[current];

        while (neighbor != nullptr) {
            int next = neighbor->destIndex;

            if (!visited[next]) {
                visited[next] = true;
                parent[next] = current;
                queue.enqueue(next);
            }

            neighbor = neighbor->next;
        }
    }

    int pathLength = 0;

    if (found) {
        int tempPath[MAX_VERTICES];
        int index = destIndex;

        while (index != -1 && pathLength < MAX_VERTICES) {
            tempPath[pathLength] = index;
            pathLength++;
            index = parent[index];
        }

        for (int i = 0; i < pathLength; i++) {
            path[i] = vertexNames[tempPath[pathLength - 1 - i]];
        }
    }

    delete[] visited;
    delete[] parent;

    return pathLength;
}

void Graph::display() const {
    for (int i = 0; i < vertexCount; i++) {
        cout << vertexNames[i] << " -> ";

        AdjNode* current = adjList[i];

        while (current != nullptr) {
            cout << vertexNames[current->destIndex];

            if (current->next != nullptr) {
                cout << ", ";
            }

            current = current->next;
        }

        cout << "\n";
    }
}

int Graph::getVertexCount() const {
    return vertexCount;
}

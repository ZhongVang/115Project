#include "Graph.h"
#include "PrioQ.h"
#include <iostream>
#include <limits>
#include <stdexcept>
using namespace std;

Graph::Graph(int num) { // Constructor
    if (num <= 0) {
        throw invalid_argument("Number of vertices must be positive");
    }
    numVertex = num;
    adjList = new Edge * [numVertex]; 
    for (int i = 0; i < numVertex; ++i) {
        adjList[i] = nullptr; 
    }
}

Graph::~Graph() { // Destructor
    for (int i = 0; i < numVertex; ++i) {
        Edge* current = adjList[i];
        while (current) {
            Edge* temp = current;
            current = current->next;
            delete temp; 
        }
    }
    delete[] adjList;
}

void Graph::InsertEdge(int u, int v, int w) { // Insert edge between vertices
    if (u < 0 || u >= numVertex || v < 0 || v >= numVertex) {
        throw invalid_argument("Invalid vertex index");
    }
    Edge* newEdge = new Edge{ v, w, adjList[u] };
    adjList[u] = newEdge;
    Edge* reverseEdge = new Edge{ u, w, adjList[v] };
    adjList[v] = reverseEdge;
}

void Graph::convertM2G(const Map& map) { // Converting Map dimensions to Graph
    int width = map.GetWidth();
    int height = map.GetHeight();

    for (int row = 0; row < height; row++) {
        for (int col = 0; col < width; col++) {
            int currVer = row * width + col;
            bool isPassable = map.IsPassable(row, col);
            if (isPassable) {
                const int dRow[] = { -1, 1, 0, 0 };
                const int dCol[] = { 0, 0, -1, 1 };
                for (int i = 0; i < 4; i++) {
                    int nRow = row + dRow[i];
                    int nCol = col + dCol[i];
                    bool isNeighborPassable = (nRow >= 0 && nRow < height && nCol >= 0 && nCol < width && map.IsPassable(nRow, nCol));
                    if (isNeighborPassable) {
                        int neighbor = nRow * width + nCol;
                        int weight = map.GetCost(nRow, nCol);
                        InsertEdge(currVer, neighbor, weight);
                    }
                }
            }
        }
    }
}

// Shortest Path algorithm
void Graph::Dijkstra(int src, int* dist, int* pred)const {
    if (src < 0 || src >= numVertex) {
        throw std::invalid_argument("Invalid source vertex");
    }
    for (int i = 0; i < numVertex; ++i) {
        dist[i] = INT_MAX;  
        pred[i] = -1;       
    }

    dist[src] = 0;
    PQ pq(numVertex);
    pq.Push(src, 0);

    while (!pq.IsEmpty()) {
        Node current = pq.ExtractMin(); 
        int u = current.vertex;
        Edge* neighbor = adjList[u];
        while (neighbor) {
            int v = neighbor->dest;
            int weight = neighbor->weight; 
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight; 
                pred[v] = u;                
                pq.Push(v, dist[v]);      
            }
            neighbor = neighbor->next; 
        }
    }
}

int Graph::GetNumVertex()const { // Helper: Return numVertex
    return numVertex;
}
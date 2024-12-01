#pragma once
#include "Map.h"

struct Edge {
	int dest;
	int weight;
	Edge* next;
};

class Graph {
private:
	int numVertex;
	Edge** adjList;
public:
	Graph(int num); // Constructor
	~Graph(); // Destructor

	void InsertEdge(int u, int v, int w);
	void convertM2G(const Map& map);
	void Dijkstra(int src, int* dist, int* pred)const;
	int GetNumVertex()const;
};
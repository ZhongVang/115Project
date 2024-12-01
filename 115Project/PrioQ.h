#pragma once
struct Node {
	int vertex;
	int weight;
};

class PQ {
private:
	Node* heap;
	int size;
	int cap;
	void HeapifyUp(int index);
	void HeapifyDown(int index);
public:
	PQ(int num); // Constructor
	~PQ(); // Destructor
	void Push(int v, int w);
	Node ExtractMin();
	Node Top() const;
	bool IsEmpty() const;
};
#include "PrioQ.h"
#include <stdexcept>
#include <iostream>
using namespace std;

PQ::PQ(int num) {
    size = 0;
    cap = num;
    heap = new Node[cap];
}

PQ::~PQ() {
    delete[] heap;
}

void PQ::Push(int v, int w) {
    if (size == cap) {
        throw overflow_error("Priority Queue is full");
    }
    Node newNode = { v, w };
    heap[size] = newNode;
    HeapifyUp(size);
    size++;
}

Node PQ::ExtractMin() {
    if (IsEmpty()) {
        throw underflow_error("Priority Queue is empty");
    }
    Node minNode = heap[0];
    heap[0] = heap[size - 1];
    size--;
    HeapifyDown(0);
    return minNode;
}

Node PQ::Top() const {
    if (IsEmpty()) {
        throw underflow_error("Priority Queue is empty");
    }
    return heap[0];
}

bool PQ::IsEmpty() const {
    return size == 0;
}

void PQ::HeapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap[index].weight < heap[parent].weight) {
            swap(heap[index], heap[parent]);
            index = parent;
        }
        else {
            index = -1; 
        }
    }
}

void PQ::HeapifyDown(int index) {
    while (index * 2 + 1 < size) {
        int leftChild = index * 2 + 1;
        int rightChild = index * 2 + 2;
        int smallest = index;

        if (leftChild < size && heap[leftChild].weight < heap[smallest].weight) {
            smallest = leftChild;
        }
        if (rightChild < size && heap[rightChild].weight < heap[smallest].weight) {
            smallest = rightChild;
        }
        if (smallest != index) {
            swap(heap[index], heap[smallest]);
            index = smallest;
        }
        else {
            return;
        }
    }
}

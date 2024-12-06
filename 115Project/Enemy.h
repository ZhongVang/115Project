#pragma once
#include "Unit.h"
#include "Graph.h"  

class Enemy : public Unit {
public:
    Enemy(int startX, int startY, const Map& mapRef, const Graph& graph);
    void Move(int newX, int newY) override;
    void Move(int playerX, int playerY, const Graph& graph, int playerMoveCost);
    bool IsValidMove(int newX, int newY)const override;
    void Roam();
    void ForceMove(int playerX, int playerY, const Graph& graph);
};

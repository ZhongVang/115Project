#include "Enemy.h"
#include "Map.h"
#include <iostream>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include <chrono>
#include <thread>
#include "Constant.h"

using namespace std;

Enemy::Enemy(int startX, int startY, const Map& mapRef, const Graph& graph)
    : Unit(startX, startY, mapRef) {
}

void Enemy::Move(int newX, int newY) {
    SetPos(newX, newY);
}

int Enemy::Move(int playerX, int playerY, const Graph& graph) {
    int distance = abs(playerX - x) + abs(playerY - y);

    if (distance <= 5) {
        int playerVertex = playerY * map.GetWidth() + playerX;
        int enemyVertex = y * map.GetWidth() + x;
        int numVertex = graph.GetNumVertex();

        int* dist = new int[numVertex];
        int* pred = new int[numVertex];
        graph.Dijkstra(enemyVertex, dist, pred);

        if (dist[playerVertex] == INT_MAX) { 
            cout << "No path found for enemy!\n";
            delete[] dist;
            delete[] pred;
            return 0; 
        }

        int nextVertex = playerVertex;
        while (pred[nextVertex] != enemyVertex && pred[nextVertex] != -1) {
            nextVertex = pred[nextVertex];
        }

        int nextX = nextVertex % map.GetWidth();
        int nextY = nextVertex / map.GetWidth();
        int moveCost = map.GetCost(nextX, nextY) * BASE_TIME;

        cout << "Enemy targeting Player!" << endl;

        if (map.EnemyIsPassable(nextX, nextY)) {
            SetPos(nextX, nextY); 
            std::this_thread::sleep_for(std::chrono::milliseconds(moveCost));
            delete[] dist;
            delete[] pred;
            return moveCost; 
        }

        delete[] dist;
        delete[] pred;
        return 0;
    }

    const int possibleMoves[4][2] = {
        {0, -1}, {0, 1}, {-1, 0}, {1, 0} 
    };

    int validMoves[4][2];
    int validMoveCount = 0;

    for (int i = 0; i < 4; ++i) {
        int newX = x + possibleMoves[i][0];
        int newY = y + possibleMoves[i][1];

        if (map.EnemyIsPassable(newX, newY)) {
            validMoves[validMoveCount][0] = newX;
            validMoves[validMoveCount][1] = newY;
            validMoveCount++;
        }
    }

    if (validMoveCount > 0) {
        int randomIndex = rand() % validMoveCount;
        int newX = validMoves[randomIndex][0];
        int newY = validMoves[randomIndex][1];

        cout << "Enemy roamed to: (" << x << ", " << y << ")" << endl;
        SetPos(newX, newY); 
        int roamDelay = map.GetCost(newX, newY) * BASE_TIME;
        std::this_thread::sleep_for(std::chrono::milliseconds(roamDelay));
        return roamDelay;
    }

    cout << "Enemy could not move!\n";
    return 0; 
}


bool Enemy::IsValidMove(int newX, int newY) const {
    if (!Unit::IsValidMove(newX, newY)) {
        return false;
    }
    Terrain destinationTerrain = map.GetTerrain(newX, newY);
    if (destinationTerrain == Wall || destinationTerrain == Secret) {
        return false;
    }
    return true;
}
#include "Enemy.h"
#include <iostream>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include <chrono>
#include <thread>

using namespace std;

Enemy::Enemy(int startX, int startY, const Map& mapRef, const Graph& graph)
    : Unit(startX, startY, mapRef) {
}

void Enemy::Move(int newX, int newY) {
    SetPos(newX, newY);
}


void Enemy::Move(int playerX, int playerY, const Graph& graph, int playerMoveCost) {
    // Calculate Manhattan distance between enemy and player
    int distance = abs(playerX - x) + abs(playerY - y);
    if (distance > 5 || map.GetTerrain(playerX, playerY) == Secret) {
        Roam();
    } else if (distance <= 5) {
        if (distance == 1) {
            SetPos(playerX, playerY);
            return;
        }

        // Player is within detection range, use Dijkstra's algorithm
        int playerVertex = playerX * map.GetWidth() + playerY;
        int enemyVertex = x * map.GetWidth() + y;
        int numVertex = graph.GetNumVertex();

        // Run Dijkstra's algorithm to find the shortest path to the player
        int* dist = new int[numVertex];
        int* pred = new int[numVertex];
        graph.Dijkstra(playerVertex, dist, pred);

        int currentVertex = enemyVertex;
        int costUsed = 0;

        // Trace the path from enemy to player
        while (costUsed <= playerMoveCost && currentVertex != playerVertex) {
            int nextVertex = pred[currentVertex];
            int nextX = nextVertex / map.GetWidth();
            int nextY = nextVertex % map.GetWidth();

            // Check if the next move is to a "Secret" terrain
            if (map.GetTerrain(nextX, nextY) == Secret) {
                Roam();
                delete[] dist;
                delete[] pred;
                return;
            }

            if (IsValidMove(nextX, nextY) && costUsed + map.GetCost(nextX, nextY) <= playerMoveCost) {
                cout << "Enemy moved to (" << nextX << ", " << nextY << ") " << endl;
                SetPos(nextX, nextY);
                costUsed += map.GetCost(nextX, nextY);
                if (costUsed == playerMoveCost) costUsed = INT_MAX;
                currentVertex = nextVertex;
            }
            else {
                currentVertex = playerVertex;
            }
        }

        delete[] dist;
        delete[] pred;
    }
}

void Enemy::ForceMove(int playerX, int playerY, const Graph& graph) {
    // Player is within detection range, use Dijkstra's algorithm
    int playerVertex = playerX * map.GetWidth() + playerY;
    int enemyVertex = x * map.GetWidth() + y;
    int numVertex = graph.GetNumVertex();

    // Run Dijkstra's algorithm to find the shortest path to the player
    int* dist = new int[numVertex];
    int* pred = new int[numVertex];
    graph.Dijkstra(playerVertex, dist, pred);

    int currentVertex = enemyVertex;
    while (currentVertex != playerVertex) {
        int nextVertex = pred[currentVertex];

        int nextX = nextVertex / map.GetWidth();
        int nextY = nextVertex % map.GetWidth();

        // Ensure we avoid secret and wall terrain
        if (map.GetTerrain(nextX, nextY) == Wall || map.GetTerrain(nextX, nextY) == Secret) {
            cout << "Path blocked! Enemy cannot pass through walls or secret terrain." << endl;
            break;
        }

        // Move to the next cell on the path
        SetPos(nextX, nextY);
        currentVertex = nextVertex;
    }

    delete[] dist;
    delete[] pred;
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

void Enemy::Roam() {
    // Player is out of range, roam randomly
    srand(static_cast<unsigned int>(time(0)));  // Seed random number generator

    // Define possible moves (dx, dy) in a static array
    const int possibleMoves[4][2] = {
        {0, -1},  // Up
        {0, 1},   // Down
        {-1, 0},  // Left
        {1, 0}    // Right
    };

    // Create a dynamic array to store valid moves
    int validMoveCount = 0;
    int** validMoves = new int* [4]; // Max 4 possible moves
    for (int i = 0; i < 4; ++i) {
        validMoves[i] = new int[2];
    }

    // Check and store valid moves
    for (int i = 0; i < 4; ++i) {
        int newX = x + possibleMoves[i][0];
        int newY = y + possibleMoves[i][1];

        if (IsValidMove(newX, newY)) {
            validMoves[validMoveCount][0] = newX;
            validMoves[validMoveCount][1] = newY;
            validMoveCount++;
        }
    }

    if (validMoveCount > 0) {
        // Choose a random valid move
        int randomIndex = rand() % validMoveCount;
        int newX = validMoves[randomIndex][0];
        int newY = validMoves[randomIndex][1];

        SetPos(newX, newY);
        cout << "Enemy moved to: (" << newX << ", " << newY << ")" << endl;

    }
    for (int i = 0; i < 4; ++i) {
        delete[] validMoves[i];
    }
    delete[] validMoves;
}
#include "Enemy.h"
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
    // Calculate Manhattan distance between enemy and player
    int distance = abs(playerX - x) + abs(playerY - y);

    if (distance <= 5) {
        if (distance < 1) {
            SetPos(playerX, playerY);
            return 0;
        }

        // Player is within detection range, use Dijkstra's algorithm
        int playerVertex = playerX * map.GetWidth() + playerY;
        int enemyVertex = x * map.GetWidth() + y;
        int numVertex = graph.GetNumVertex();

        // Run Dijkstra's algorithm to find the shortest path to the player
        int* dist = new int[numVertex];
        int* pred = new int[numVertex];
        graph.Dijkstra(playerVertex, dist, pred);


        if (pred[enemyVertex] == -1) {
            delete[] dist;
            delete[] pred;
            return 0; // If no path, return a delay of 0 (no movement)
        }

        int currentVertex = enemyVertex;

        // Calculate the terrain cost of the first cell the enemy moves into
        int nextVertex = pred[currentVertex];
        int nextX = nextVertex / map.GetWidth();
        int nextY = nextVertex % map.GetWidth();
        int enemyMoveDelay = map.GetCost(nextX, nextY) * BASE_TIME; // Delay based on terrain cost

        // Enemy moves, update its position
        if (IsValidMove(nextX, nextY)) {
            SetPos(nextX, nextY);
            currentVertex = nextVertex;
            cout << "Enemy moved to: (" << nextX << ", " << nextY << ")" << endl;
        }
        else {
            // Player is out of range, roam randomly
            srand(time(0));  // Seed random number generator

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
                cout << "Enemy roamed to: (" << newX << ", " << newY << ")" << endl;

                // Delay the enemy's movement based on terrain cost
                int roamDelay = map.GetCost(newX, newY) * BASE_TIME;
                std::this_thread::sleep_for(std::chrono::milliseconds(roamDelay));

                // Clean up dynamic memory
                for (int i = 0; i < 4; ++i) {
                    delete[] validMoves[i];
                }
                delete[] validMoves;

                return roamDelay;
            }
            for (int i = 0; i < 4; ++i) {
                delete[] validMoves[i];
            }
            delete[] validMoves;

            return 0;
        }

        // Delay the enemy's movement based on terrain cost
        std::this_thread::sleep_for(std::chrono::milliseconds(enemyMoveDelay));

        delete[] dist;
        delete[] pred;

        // Return the enemy's move delay
        return enemyMoveDelay;

    }
    else {
        // Player is out of range, roam randomly
        srand(time(0));  // Seed random number generator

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
            cout << "Enemy roamed to: (" << newX << ", " << newY << ")" << endl;

            // Delay the enemy's movement based on terrain cost
            int roamDelay = map.GetCost(newX, newY) * BASE_TIME;
            std::this_thread::sleep_for(std::chrono::milliseconds(roamDelay));

            // Clean up dynamic memory
            for (int i = 0; i < 4; ++i) {
                delete[] validMoves[i];
            }
            delete[] validMoves;

            return roamDelay;
        }
        for (int i = 0; i < 4; ++i) {
            delete[] validMoves[i];
        }
        delete[] validMoves;

        return 0;
    }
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
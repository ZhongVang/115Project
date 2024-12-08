#include "Enemy.h"
#include <iostream>
using namespace std;

Enemy::Enemy(int startX, int startY, const Map& mapRef, const Graph& graph) // Constructor
	: Unit(startX, startY, mapRef) {
}

void Enemy::Move(int newX, int newY) { // Just for overriding Unit class
	SetPos(newX, newY);
}

// Move function
void Enemy::Move(int playerX, int playerY, const Graph& graph, int playerMoveCost) {
	// Calculate distance
	int distance = abs(playerX - x) + abs(playerY - y);
	if (distance > 8 || map.GetTerrain(playerX, playerY) == Secret) { // Not tracking state
		Roam();
		return;
	}
	if (distance == 1) { // Enemy catches player
		SetPos(playerX, playerY);
		return;
	}

	// Calculate vertex positions
	int playerVertex = playerX * map.GetWidth() + playerY;
	int enemyVertex = x * map.GetWidth() + y;

	// Calculate shortest path
	int numVertex = graph.GetNumVertex();
	int* dist = new int[numVertex];
	int* pred = new int[numVertex];
	graph.Dijkstra(playerVertex, dist, pred);

	int currentVertex = enemyVertex;
	int costUsed = 0;

	// Trace the path from enemy to player
	while (costUsed < playerMoveCost && currentVertex != playerVertex) {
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
		// Check if move valid and Enemy cost + move < playerMoveCost
		if (IsValidMove(nextX, nextY) && costUsed + map.GetCost(nextX, nextY) <= playerMoveCost) {
			cout << "Officer moved to (" << nextX << ", " << nextY << ") " << endl;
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

// If space is inputted
void Enemy::ForceMove(int playerX, int playerY, const Graph& graph) {
	// Calculate vertex positions
	int playerVertex = playerX * map.GetWidth() + playerY;
	int enemyVertex = x * map.GetWidth() + y;

	// Calculate shortest path
	int numVertex = graph.GetNumVertex();
	int* dist = new int[numVertex];
	int* pred = new int[numVertex];
	graph.Dijkstra(playerVertex, dist, pred);

	int nextVertex = pred[enemyVertex];
	int nextX = nextVertex / map.GetWidth();
	int nextY = nextVertex % map.GetWidth();

	// Ensure we avoid secret and wall terrain
	if (IsValidMove(nextX, nextY)) {
		cout << "Officer moved to (" << nextX << ", " << nextY << ") " << endl;
		SetPos(nextX, nextY);
	}

	delete[] dist;
	delete[] pred;
}

// Helper: Check if next cell is Wall/Secret Terrain
bool Enemy::IsValidMove(int newX, int newY) const { 
	if (!Unit::IsValidMove(newX, newY)) {
		return false;
	}
	Terrain destinationTerrain = map.GetTerrain(newX, newY);
	if (destinationTerrain == Wall || destinationTerrain == Secret ||
		(map.GetEnemyX(0) == newX && map.GetEnemyY(0) == newY) || 
		(map.GetEnemyX(1) == newX && map.GetEnemyY(1) == newY)){
		return false;
	}
	return true;
}

void Enemy::Roam() { // Player is out of range, roam randomly
	srand(static_cast<unsigned int>(time(0)));

	// Define possible moves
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

	// Choose a random valid move
	if (validMoveCount > 0) {
		int randomIndex = rand() % validMoveCount;
		int newX = validMoves[randomIndex][0];
		int newY = validMoves[randomIndex][1];

		SetPos(newX, newY);
		cout << "Officer moved to: (" << newX << ", " << newY << ")" << endl;

	}
	for (int i = 0; i < 4; ++i) {
		delete[] validMoves[i];
	}
	delete[] validMoves;
}
#include "Game.h"
#include <iostream>
#include <limits.h>
#include <cstdlib>
using namespace std;

Game::Game(Map& map, Player& player, Enemy& enemy) : map(map), player(player), enemy(enemy){}

Game::~Game() {}

void Game::GameLoop() {

}

bool Game::WinLossCheck() {
	if (player.GetX() == enemy.GetX() && player.GetY() == enemy.GetY()) {
		cout << "Game Over! The enemy got you!" << endl;
		return true;
	}
	return false;
}

bool Game::PlayerMove(char move) {
	int newX = player.GetX();
	int newY = player.GetY();

	if (move == 'w') {
		newY -= 1;
	}
	else if (move == 's') {
		newY += 1;
	}
	else if (move == 'a') {
		newX -= 1;
	}
	else if (move == 'd') {
		newX += 1;
	}

	if (!IsValidMove(newX, newY)) {
		cout << "Invalid move" << endl;
		return false;
	}

	int cost = GetMoveCost(newX, newY);
	SetPlayerPos(newX, newY);
	return true;
}

bool Game::IsValidMove(int x, int y) {
	return map.IsPassable(x, y);
}

int Game::GetMoveCost(int x, int y) {
	Terrain terrain = map.GetTerrain(x, y);
	switch (terrain) {
	case Empty: return 1;
	case Wall: return INT_MAX;
	case Secret: return 1;
	case Win: return 1;
	case Grass: return 3;  
	default: return 1; 
	}
}

bool Game::IsOnGrass() {
	Terrain playerTerrain = map.GetTerrain(player.GetX(), player.GetY());
	return playerTerrain == Grass;
}

void Game::EnemyMove() {
	int totalEnemyMoveCost = 0;
	int playerMoveCost = GetMoveCost(player.GetX(), player.GetY());  

	while (totalEnemyMoveCost < playerMoveCost) {
		int moveCost = GetMoveCost(enemy.GetX(), enemy.GetY());  

		if (MoveEToP()) {
			totalEnemyMoveCost += moveCost;
			cout << "Enemy moved, accumulated cost: " << totalEnemyMoveCost << endl;
		}

		if (WinLossCheck()) {
			return; 
		}
	}
}

bool Game::MoveEToP() {
	if (enemy.GetX() < player.GetX()) {
		enemy.SetPos(enemy.GetX() + 1, enemy.GetY());
	}
	else if (enemy.GetX() > player.GetX()) {
		enemy.SetPos(enemy.GetX() - 1, enemy.GetY());
	}

	if (enemy.GetY() < player.GetY()) {
		enemy.SetPos(enemy.GetX(), enemy.GetY() + 1);
	}
	else if (enemy.GetY() > player.GetY()) {
		enemy.SetPos(enemy.GetX(), enemy.GetY() - 1);
	}

	if (map.IsPassable(enemy.GetX(), enemy.GetY())) {
		return true; 
	}
	return false;
}

void Game::SetPlayerPos(int x, int y) {
	player.SetPos(x, y);
}

void Game::SetEnemyPos(int x, int y) {
	enemy.SetPos(x, y);
}

void Game::GameLoop() {
	while (true) {
		// Step 1: Check for Win/Loss condition before any movement
		if (WinLossCheck()) {
			break;  // End game if player wins or loses
		}

		// Step 2: Get Player's Move Input
		char playerMove;
		cout << "Enter your move (w/a/s/d): ";
		cin >> playerMove;

		// Step 3: Player Moves
		if (!PlayerMove(playerMove)) {
			continue;  // If the player move is invalid, skip enemy move
		}

		// Step 4: Check for Win/Loss after Player's Move
		if (WinLossCheck()) {
			break;  // Exit if the game ends
		}

		// Step 5: Check if Player is on Grass and allow Enemy to Move
		if (WinLossCheck()) {
			EnemyMove();  // Enemy moves until their cost >= player's cost
		}

		// Step 6: Check for Win/Loss after Enemy's Move
		if (WinLossCheck()) {
			break;  // Exit if the game ends
		}
	}
}
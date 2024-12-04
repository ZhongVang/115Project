#pragma once
#include "Map.h"
#include "Player.h"
#include "Enemy.h"
#include "Graph.h"
using namespace std;

class Game {
private:
	Map& map;
	Player& player;
	Enemy& enemy;
	bool WinLossCheck();
	bool PlayerMove(char move);
	void EnemyMove();
	bool MoveEToP();
	bool IsValidMove(int x, int y);
	int GetMoveCost(int x, int y);
	bool IsOnGrass();
	void SetPlayerPos(int x, int y);
	void SetEnemyPos(int x, int y);
	int GetPlayerMoveCost();

public:
	Game(Map& map, Player& player, Enemy& enemy);
	~Game();
	void GameLoop();
};
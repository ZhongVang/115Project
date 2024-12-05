#pragma once
#include "Graph.h"
#include "Player.h"
#include "Enemy.h"
#include "Constant.h"
#include <string> 
#include <iostream>
#include <fstream>
using namespace std;

class Game {
public:
	Game();
	~Game();
	void Run();

private:
	void DisplayInstructions();
	void InitializeGame();
	void GameLoop();
	Map map;
	Graph graph;
	Player* player;
	Enemy* enemy;
	bool GameOver;
	string filename;
	int mapnum;
};
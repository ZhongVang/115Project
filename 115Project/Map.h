#pragma once
#include <string> 
#include <iostream>
#include <fstream>

enum Terrain {
	Wall,
	Grass,
	Empty,
	Secret,
	Win
};

class Map {
private:
	int width, height;
	Terrain* terrainGrid;
	int playerX, playerY;
	int enemyX[2];
	int enemyY[2];

public:
	Map(int w, int h); // Constructor
	~Map(); // Destructor
	void SetTerrain(int x, int y, int type);
	Terrain GetTerrain(int x, int y)const;
	bool IsPassable(int x, int y)const;
	int GetWidth()const;
	int GetHeight()const;
	std::pair<int, int> GetSecretPos() const;
	std::pair<int, int> GetWinPos() const;
	void Load(const std::string& filename);
	int GetCost(int x, int y) const;
	int Terrain2Char(Terrain terrain) const;
	void SetPlayerPos(int x, int y);
	void SetEnemyPos(int index, int x, int y);
	bool Collision()const;
	void Display() const;
	int GetPlayerX()const;
	int GetPlayerY()const;
	int GetEnemyX(int index)const;
	int GetEnemyY(int index)const;
};
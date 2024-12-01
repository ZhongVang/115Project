#include "Map.h"
#include <limits>
#include <stdexcept>
using namespace std;

Map::Map(int w, int h) {
	width = w;
	height = h;
    playerX = -1;
    playerY = -1;
    enemyX = -1;
    enemyY = -1;
	terrainGrid = new Terrain[width * height];
}

Map::~Map() {
	delete[] terrainGrid;
}

void Map::SetTerrain(int x, int y, int type) {
	if (x < 0 || x >= width || y < 0 || y >= height) {
		throw out_of_range("Invalid coordinates");
	}
	terrainGrid[y * width + x] = static_cast<Terrain>(type);
}

Terrain Map::GetTerrain(int x, int y) const {
	if (x < 0 || x >= width || y < 0 || y >= height) {
		throw out_of_range("Invalid coordinates");
	}
	return terrainGrid[y * width + x];
}

int Map::GetWidth() const {
	return width;
}

int Map::GetHeight() const {
	return height;
}

bool Map::IsPassable(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        cout << "Out of bounds!" << endl;
        return false;
    }
    Terrain terrain = terrainGrid[y * width +x];
    return terrain != Wall;  
}


void Map::Load(const string& filename) {
    ifstream file(filename);
    if (!file) {
        throw runtime_error("Failed to open file.");
    }
    playerX = playerY = -1;
    enemyX = enemyY = -1;
    file >> width >> height;
    file.ignore(numeric_limits<streamsize>::max(), '\n');
    if (terrainGrid) {
        delete[] terrainGrid;
    }
    terrainGrid = new Terrain[width * height];
    string line;
    bool gameSetupCompleted = true;  

    for (int i = 0; i < height; ++i) {
        if (!getline(file, line) || line.length() < width) {
            throw runtime_error("File does not contain enough rows or columns.");
        }

        for (int j = 0; j < width; ++j) {
            char ch = line[j];
            int index = i * width + j;
            if (ch == 'W') {
                terrainGrid[index] = Wall;
            }
            else if (ch == 'G') {
                terrainGrid[index] = Grass;
            }
            else if (ch == ' ') {
                terrainGrid[index] = Empty;
            }
            else if (ch == 'S') {
                terrainGrid[index] = Secret;
            }
            else if (ch == 'X') {
                terrainGrid[index] = Unit;
            }
            else if (ch == 'P') {
                if (playerX != -1 && playerY != -1) {
                    throw runtime_error("Multiple player positions in file.");
                }
                terrainGrid[index] = Empty;
                SetPlayerPos(j, i);
                gameSetupCompleted = false;  
            }
            else if (ch == 'E') {
                if (enemyX != -1 && enemyY != -1) {
                    throw runtime_error("Multiple enemy positions in file.");
                }
                terrainGrid[index] = Empty;
                SetEnemyPos(j, i);
                gameSetupCompleted = false;  
            }
            else {
                throw runtime_error("Unknown terrain type in file.");
            }
            if (!gameSetupCompleted) {
                gameSetupCompleted = true;  
            }
        }
    }
    file.close();
}


int Map::GetCost(int x, int y) const {
    Terrain terrain = GetTerrain(x, y);
    switch (terrain) {
    case Wall: return 0;  
    case Grass: return 3;  
    case Secret: return 5; 
    case Empty: return 1;  
    case Unit: return 0;
    default:
        throw runtime_error("Invalid terrain type");
    }
}

int Map::Terrain2Char(Terrain terrain) const {
    switch (terrain) {
    case Wall: return 'W';
    case Grass: return 'G';
    case Empty: return ' ';
    case Secret: return 'S';
    case Unit: return 'X';
    default:
        return '?';  
    }
}

void Map::Display() {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (x == playerX && y == playerY) {
                cout << "P "; 
            }
            else if (x == enemyX && y == enemyY) {
                cout << "E ";  
            }
            else {
                char terrainChar = Terrain2Char(GetTerrain(x, y));
                cout << terrainChar << " "; 
            }
        }
        cout << endl;
    }
    cout << "\n-------------------------------------------------\n";
}

pair<int, int> Map::GetSecretPos() const {
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            int index = i * width + j;
            if (terrainGrid[index] == Secret) {
                return { j, i }; 
            }
        }
    }
    return { -1, -1 };
}


void Map::SetPlayerPos(int x, int y) {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        throw runtime_error("Invalid coordinates for player position.");
    }
    playerX = x;
    playerY = y;
}

void Map::SetEnemyPos(int x, int y) {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        throw runtime_error("Invalid coordinates for enemy position.");
    }
    enemyX = x;
    enemyY = y;
}


bool Map::Collision() const {
    return (playerX == enemyX && playerY == enemyY);
}

int Map::GetPlayerX() const {
    return playerX;
}

int Map::GetPlayerY() const {
    return playerY;
}

int Map::GetEnemyX() const {
    return enemyX;
}

int Map::GetEnemyY() const {
    return enemyY;
}

#include "Map.h"
#include <limits>
#include <stdexcept>
using namespace std;

Map::Map(int w, int h) {
	width = w;
	height = h;
    playerX = playerY = enemyX[0] = enemyY[0] = enemyX[1] = enemyY[1] = -1;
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
    playerX = playerY = enemyX[0] = enemyY[0] = enemyX[1] = enemyY[1] = -1;
    int numEnemy = 0;
    file >> width >> height;
    file.ignore(numeric_limits<streamsize>::max(), '\n');
    if (terrainGrid) {
        delete[] terrainGrid;
    }
    terrainGrid = new Terrain[width * height];
    string line;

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
            else if (ch == 'O') {
                terrainGrid[index] = Win;
            }
            else if (ch == 'P') {
                if (playerX != -1 && playerY != -1) {
                    throw runtime_error("Multiple player positions in file.");
                }
                terrainGrid[index] = Empty;
                SetPlayerPos(j, i);
            }
            else if (ch == 'E') {
                if (numEnemy >= 2) {
                    throw runtime_error("Too many enemy positions in file.");
                }
                terrainGrid[index] = Empty;
                SetEnemyPos(numEnemy, j, i);
                numEnemy++;
            }
            else {
                throw runtime_error("Unknown terrain type in file.");
            }
        }
    }
    file.close();
}


int Map::GetCost(int x, int y) const {
    Terrain terrain = GetTerrain(x, y);
    switch (terrain) {
    case Wall: return INT_MAX;  
    case Grass: return 3;  
    case Secret: return 1; 
    case Empty: return 1;  
    case Win: return 0;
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
    case Win: return 'O';
    default:
        return '?';  
    }
}

void Map::Display() const {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (x == enemyX[0] && y == enemyY[0]) {
                cout << "\xF0\x9F\x91\xAE"; 
            }
            else if (x == enemyX[1] && y == enemyY[1]) {
                cout << "\xF0\x9F\x91\xAE";  
            }
            else if (x == playerX && y == playerY) {
                cout << "\xF0\x9F\xA6\xB9";
            }
            else if (GetTerrain(x, y) == Wall) {
                cout << "\xF0\x9F\xA7\xB1";
            }
            else if (GetTerrain(x, y) == Secret) {
                cout << "\xF0\x9F\x8C\xAB ";
            }
            else if (GetTerrain(x, y) == Grass) {
                cout << "\xF0\x9F\x8C\xBF";
            }
            else if (GetTerrain(x, y) == Win) {
                cout << "\xF0\x9F\x9A\x81";
            }
            else {
                char terrChar = Terrain2Char(GetTerrain(x, y));
                cout << terrChar << " ";
            }

        }
        cout << endl;
    }
    cout << "-------------------------------------------------\n";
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

pair<int, int> Map::GetWinPos() const {
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            int index = i * width + j;
            if (terrainGrid[index] == Win) {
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

void Map::SetEnemyPos(int index, int x, int y) {
    if (x < 0 || x >= width || y < 0 || y >= height || index < 0 || index >=2) {
        throw runtime_error("Enemy position could not be set");
    }
    enemyX[index] = x;
    enemyY[index] = y;
}


bool Map::Collision() const {
    return ((playerX == enemyX[0] && playerY == enemyY[0]) || (playerX == enemyX[1] && playerY == enemyY[1]));
}

int Map::GetPlayerX() const {
    return playerX;
}

int Map::GetPlayerY() const {
    return playerY;
}

int Map::GetEnemyX(int index) const {
    return enemyX[index];
}

int Map::GetEnemyY(int index) const {
    return enemyY[index];
}

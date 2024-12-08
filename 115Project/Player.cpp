#include "Player.h"
#include "Map.h"  
#include <thread>
#include <iostream>
#include <chrono>
using namespace std;

Player::Player(int startX, int startY, const Map& mapRef)
    : Unit(startX, startY, mapRef) {
}

void Player::Move(int newX, int newY) {
    SetPos(newX, newY);
}

int Player::Move(char direction, const Enemy& enemy1, const Enemy& enemy2, bool & gameOver) {
    int newX = x, newY = y;

    // Determine new coordinates based on the direction
    if (direction == 'w') newY -= 1;
    else if (direction == 's') newY += 1;
    else if (direction == 'a') newX -= 1;
    else if (direction == 'd') newX += 1;
    else {
        cout << "Invalid input. Use w/a/s/d, or space." << endl;
        return -1;
    }

    // Validate the move (check if the new position is valid)
    if (!IsValidMove(newX, newY)) {
        return -1;
    }

    // Check if the player is adjacent to the enemy and trying to move into the enemy's cell
    if ((newX == enemy1.GetX() && newY == enemy1.GetY()) || (newX == enemy2.GetX() && newY == enemy2.GetY())) {
        SetPos(newX, newY);
        cout << "The enemy is in that direction! You lose!" << endl;
        gameOver = true;
        return 0;
    }
    pair<int, int> win = map.GetWinPos();
    if (win.first != -1 && newX == win.first && newY == win.second) {
        SetPos(newX, newY);
        cout << "Congratulations! You reached the winning square!" << endl;
        gameOver = true;
        return 0;
    }

    cout << "Player moves to: (" << newX << ", " << newY << ") with cost " << map.GetCost(newX, newY) << endl;
    SetPos(newX, newY);
    return map.GetCost(newX, newY);
}

bool Player::IsValidMove(int newX, int newY) const {
    if (newX < 0 || newX >= map.GetWidth() || newY < 0 || newY >= map.GetHeight()) {
        return false; 
    }
    return map.IsPassable(newX, newY);  
}





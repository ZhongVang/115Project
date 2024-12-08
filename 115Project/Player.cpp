#include "Player.h"
#include "Map.h"  
#include <iostream>
using namespace std;

Player::Player(int startX, int startY, const Map& mapRef) // Constructor
    : Unit(startX, startY, mapRef) {
}

void Player::Move(int newX, int newY) { // Just for overriding Unit class
    SetPos(newX, newY);
}

int Player::Move(char direction, const Enemy& enemy1, const Enemy& enemy2, bool & gameOver) { // Move 
    int newX = x, newY = y;

    // Update coordinates based on key input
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

    // Game ends if player moves into enemy
    if ((newX == enemy1.GetX() && newY == enemy1.GetY()) || (newX == enemy2.GetX() && newY == enemy2.GetY())) {
        cout << "The officers is in that direction! You lose!" << endl;
        gameOver = true;
        return 0;
    }
    if (WinCheck(newX, newY)) { // Check win condition
        SetPos(newX, newY);
        cout << "Congratulations! You got away with the money!" << endl;
        gameOver = true;
        return 0;
    }

    cout << "Player moves to: (" << newX << ", " << newY << ")" << endl;
    SetPos(newX, newY);
    return map.GetCost(newX, newY); // Return cost of moving terrain
}

// Helper: Check player coords == Win Terrain coords
bool Player::WinCheck(int newX, int newY)const { 
    auto win = map.GetWinPos();
    return win.first != -1 && newX == win.first && newY == win.second;
}

// Helper: Checks if cell is out of bounds/Wall
bool Player::IsValidMove(int newX, int newY) const {
    if (newX < 0 || newX >= map.GetWidth() || newY < 0 || newY >= map.GetHeight()) {
        return false; 
    }
    return map.IsPassable(newX, newY);  
}





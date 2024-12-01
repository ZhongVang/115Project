#include "Player.h"
#include "Map.h"  
#include "Constant.h"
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

bool Player::Move(char direction, int& remainingTime) {
    int newX = x, newY = y;

    // Determine new coordinates based on the direction
    if (direction == 'w') newY -= 1;
    else if (direction == 's') newY += 1;
    else if (direction == 'a') newX -= 1;
    else if (direction == 'd') newX += 1;
    else {
        cout << "Invalid input. Use w/a/s/d.\n";
        return false;
    }

    // Validate the move
    if (!IsValidMove(newX, newY)) {
        cout << "Move is invalid!\n";
        return false;
    }

    // Get terrain cost of the destination cell
    int moveCost = map.GetCost(newX, newY) * BASE_TIME;

    // Check if the player has enough remaining time for this move
    if (moveCost > remainingTime) {
        cout << "Not enough time for this move.\n";
        return false;
    }

    // Update the player's position and reduce the remaining time
    SetPos(newX, newY);
    remainingTime -= moveCost;

    cout << "Player moved to: (" << newX << ", " << newY << ") with " << remainingTime << "ms left.\n";
    return true;
}

bool Player::IsValidMove(int newX, int newY) const {
    if (newX < 0 || newX >= map.GetHeight() || newY < 0 || newY >= map.GetWidth()) {
        return false; 
    }
    return map.IsPassable(newX, newY);  
}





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

bool Player::Move(char direction, int& remainingTime, const Enemy& enemy) {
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

    // Validate the move (check if the new position is valid)
    if (!IsValidMove(newX, newY)) {
        cout << "Move is invalid!\n";
        return false;
    }

    // Get terrain cost of the destination cell
    int moveCost = map.GetCost(newX, newY) * BASE_TIME;

    // Check if the player is attempting to move to the secret path
    pair<int, int> secretPath = map.GetSecretPos();
    if (newX == secretPath.first && newY == secretPath.second) {
        // Teleport the player to the other side of the secret path
        cout << "Player entered secret path! Teleporting...\n";

        // Teleportation logic based on direction
        if (direction == 'w') newY -= 2;  // Adjust based on your grid logic
        else if (direction == 's') newY += 2;
        else if (direction == 'a') newX -= 2;
        else if (direction == 'd') newX += 2;

        // Ensure the new position is within bounds (if needed)
        if (IsValidMove(newX, newY)) {
            SetPos(newX, newY);  // Update the player's position after teleportation
            remainingTime -= moveCost;  // Deduct time for the teleportation move
            cout << "Player teleported to: (" << newX << ", " << newY << ")" << endl;
            return true;  // Exit the move after teleportation
        }
        else {
            cout << "Teleportation move is out of bounds!\n";
            return false;  // Teleport failed, invalid position
        }
    }

    // Check if the player is adjacent to the enemy and trying to move into the enemy's cell
    if (IsAdjToEnemy(enemy) && newX == enemy.GetX() && newY == enemy.GetY()) {
        cout << "The enemy is in that direction! You lose!" << endl;
        GameOver();  // Call your game over logic here
        return false;
    }

    // Check if the player has enough remaining time for this move
    if (moveCost > remainingTime) {
        cout << "Not enough time for this move.\n";
        return false;
    }
    cout << "Player attempting move to: (" << newX << ", " << newY << ")\n";

    // Update the player's position and reduce the remaining time
    SetPos(newX, newY);
    remainingTime -= moveCost;

    cout << "Player moved to: (" << newX << ", " << newY << ") with " << remainingTime << "ms left.\n";
    return true;
}



bool Player::IsAdjToEnemy(const Enemy& enemy) const {
    // Check if the player is adjacent to the enemy (8 directions)
    return (abs(x - enemy.GetX()) <= 1 && abs(y - enemy.GetY()) <= 1);
}

void Player::GameOver() {
    // Game over logic
    cout << "Game Over!" << endl;
    // Perform any necessary cleanup or exit operations here
    exit(0);  // Exit the game
}


bool Player::IsValidMove(int newX, int newY) const {
    if (newX < 0 || newX >= map.GetWidth() || newY < 0 || newY >= map.GetHeight()) {
        return false; 
    }
    return map.IsPassable(newX, newY);  
}





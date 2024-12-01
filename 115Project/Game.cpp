#include "Map.h"
#include "Graph.h"
#include "Player.h"
#include "Enemy.h"
#include "Constant.h"
#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <cstdlib>
using namespace std;

void DisplayInstructions() {
    cout << "Welcome to the 2D Shortest Path Game!\n";
    cout << "Controls: Use 'w', 'a', 's', 'd' to move the player.\n";
    cout << "Goal: Avoid the enemy and navigate the map!\n";
    cout << "Game ends if the enemy reaches the player's position.\n";
    cout << "\n-------------------------------------------------\n";
}

int main() {
    try {
        string filename;
        int mapnum;
        cout << "Enter the map number: ";
        cin >> mapnum;
        if (mapnum == 1) {
            filename = "Map1.txt";
        }
        else if (mapnum == 2) {
            filename = "Map2.txt";
        }

        // Initialize map and load the selected map
        Map map(0, 0);
        map.Load(filename);
        map.Display();

        // Initialize the graph and convert the map to graph representation
        Graph graph(map.GetWidth() * map.GetHeight());
        graph.convertM2G(map);

        // Initialize player and enemy
        Player player(map.GetPlayerX(), map.GetPlayerY(), map);
        Enemy enemy(map.GetEnemyX(), map.GetEnemyY(), map, graph);

        // Display game instructions
        DisplayInstructions();

        bool gameOver = false;

        while (!gameOver) {
            system("cls");
            DisplayInstructions();
            map.SetPlayerPos(player.GetX(), player.GetY());
            map.SetEnemyPos(enemy.GetX(), enemy.GetY());
            map.Display();

            // Check if player reached the secret path or the win condition
            pair<int, int> WinSQ = map.GetSecretPos();
            if (WinSQ.first != -1 && player.GetX() == WinSQ.first && player.GetY() == WinSQ.second) {
                cout << "Congratulations! You reached the winning square!" << endl;
                break; // Exit the loop since the player won
            }

            // Check if the player reached the 'O' (winning) square
            if (map.GetTerrain(player.GetX(), player.GetY()) == 'O') {
                cout << "Congratulations! You won the game!" << endl;
                break; // Exit the loop since the player won
            }

            // Check for collision
            if (map.Collision()) {
                cout << "Game Over! The enemy caught you!" << endl;
                break;
            }

            // Get enemy movement delay
            int enemyMoveDelay = enemy.Move(player.GetX(), player.GetY(), graph);

            // Allow player to make moves while the enemy "waits"
            int remainingTime = enemyMoveDelay;
            while (remainingTime > 0 && !gameOver) {
                cout << "Enter your move (w/a/s/d): ";
                char move;
                cin >> move;

                // Attempt the player's move, passing enemy object to check proximity for Secret Terrain
                bool moveSuccess = player.Move(move, remainingTime, enemy);

                if (moveSuccess) {
                    // Deduct move time from the remaining delay
                    int moveCost = map.GetCost(player.GetX(), player.GetY()) * BASE_TIME;
                    remainingTime -= moveCost;

                    // Check if the player reached the 'O' square again after moving
                    if (map.GetTerrain(player.GetX(), player.GetY()) == 'O') {
                        cout << "Congratulations! You won the game!" << endl;
                        gameOver = true; // End the game loop
                        break; // Exit the loop since the player won
                    }

                    // Check for collision after the move
                    if (map.Collision()) {
                        cout << "Game Over! The enemy caught you!" << endl;
                        gameOver = true; // End the game loop
                    }
                }
                else {
                    cout << "Invalid move. Try again.\n";
                }
            }
        }

    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}

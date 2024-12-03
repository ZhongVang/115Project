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

        Map map(0, 0);
        map.Load(filename);
        map.Display();

        Graph graph(map.GetWidth() * map.GetHeight());
        graph.convertM2G(map);

        Player player(map.GetPlayerX(), map.GetPlayerY(), map);
        Enemy enemy(map.GetEnemyX(), map.GetEnemyY(), map, graph);

        DisplayInstructions();
        bool gameOver = false;

        while (!gameOver) {
            system("cls");
            DisplayInstructions();
            map.SetPlayerPos(player.GetX(), player.GetY());
            map.SetEnemyPos(enemy.GetX(), enemy.GetY());
            map.Display();

            if (map.GetTerrain(player.GetX(), player.GetY()) == 'O') {
                cout << "Congratulations! You won the game!" << endl;
                break;
            }

            if (map.Collision()) {
                cout << "Game Over! The enemy caught you!" << endl;
                break;
            }

            // Enemy movement
            int enemyMoveDelay = enemy.Move(player.GetX(), player.GetY(), graph);

            // Allow player to make moves
            int remainingTime = max(enemyMoveDelay, 100); // Prevent no-delay situations
            while (remainingTime > 0 && !gameOver) {
                cout << "Enter your move (w/a/s/d): ";
                char move;
                cin >> move;

                // Player attempts to move
                bool moveSuccess = player.Move(move, remainingTime, enemy);

                if (moveSuccess) {
                    int moveCost = map.GetCost(player.GetX(), player.GetY()) * BASE_TIME;
                    remainingTime -= moveCost;

                    // Check win condition after moving
                    if (map.GetTerrain(player.GetX(), player.GetY()) == 'O') {
                        cout << "Congratulations! You won the game!" << endl;
                        gameOver = true;
                        break;
                    }

                    // Check for collision after moving
                    if (map.Collision()) {
                        cout << "Game Over! The enemy caught you!" << endl;
                        gameOver = true;
                        break;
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

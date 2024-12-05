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
        else if (mapnum == 3) {
            filename = "Map3.txt";
        }

        // Initialize map and load the selected map
        Map map(0, 0);
        map.Load(filename);

        // Initialize the graph and convert the map to graph representation
        Graph graph(map.GetWidth() * map.GetHeight());
        graph.convertM2G(map);

        // Initialize player and enemy
        Player player(map.GetPlayerX(), map.GetPlayerY(), map);
        Enemy enemy(map.GetEnemyX(), map.GetEnemyY(), map, graph);

        bool validMove = true;
        bool gameOver = false;

        while (!gameOver) {
            system("cls");
            DisplayInstructions();

            // Update and display the map with current player and enemy positions
            map.SetPlayerPos(player.GetX(), player.GetY());
            map.SetEnemyPos(enemy.GetX(), enemy.GetY());
            map.Display();


            bool moveSuccess = false; 
            char move;
            do {
                cout << "Enter your move (w/a/s/d): ";
                cin >> move;
                moveSuccess = player.Move(move, enemy, gameOver);
                if (gameOver) {
                    exit(0);
                }
                if (!moveSuccess) {
                    cout << "Invalid move. Try again.\n";
                }
            } while (!moveSuccess);

            if (map.Collision()) {
                cout << "Game Over! The enemy caught you!" << endl;
                gameOver = true;
            }
            // Get enemy movement delay
            enemy.Move(player.GetX(), player.GetY(), graph);

            // Check for collision
            if (map.Collision()) {
                cout << "Game Over! The enemy caught you!" << endl;
                gameOver = true;
            }

            /*this_thread::sleep_for(chrono::milliseconds(400));*/
        }

    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}

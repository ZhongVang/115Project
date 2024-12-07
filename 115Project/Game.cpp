#include "Map.h"
#include "Graph.h"
#include "Player.h"
#include "Enemy.h"
#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <conio.h>
using namespace std;

static void DisplayInstructions() {
    cout << "Welcome to the 2D Shortest Path Game!\n";
    cout << "Controls: Use 'w', 'a', 's', 'd' to move the player.\n";
    cout << "Goal: Avoid the enemy and navigate the map!\n";
    cout << "Game ends if the enemy reaches the player's position.\n";
    cout << "\n-------------------------------------------------\n";
}

int main() {
    try {
        string filename;
        int mapnum = 0;
        cout << "Enter the map number: ";
        while (!_kbhit()) {}
        mapnum = _getch() - '0';
        if (mapnum == 1) {
            filename = "Map1.txt";
        }
        else if (mapnum == 2) {
            filename = "Map2.txt";
        }
        else if (mapnum == 3) {
            filename = "Map3.txt";
        }
        else if (mapnum == 4) {
            filename = "Map4.txt";
        }
        else{
            filename = "Map5.txt";
        }

        // Initialize map and load the selected map
        Map map(0, 0);
        map.Load(filename);

        // Initialize the graph and convert the map to graph representation
        Graph graph(map.GetWidth() * map.GetHeight());
        graph.convertM2G(map);

        // Initialize player and enemy
        Player player(map.GetPlayerX(), map.GetPlayerY(), map);
        Enemy enemy1(map.GetEnemyX(0), map.GetEnemyY(0), map, graph);
        Enemy enemy2(map.GetEnemyX(1), map.GetEnemyY(1), map, graph);

        bool gameOver = false;
        
        while (!gameOver) {
            //system("cls");  // Clear terminal before displaying instructions/map
            DisplayInstructions();

            // Update and display the map with current player and enemy positions
            map.SetPlayerPos(player.GetX(), player.GetY());
            map.SetEnemyPos(0, enemy1.GetX(), enemy1.GetY());
            map.SetEnemyPos(1, enemy2.GetX(), enemy2.GetY());
            map.Display();

            char move;
            int playerMoveCost = 0;

            while (true) {
                cout << "Enter your move (w/a/s/d, or space): " << endl;

                // Wait until a key is pressed
                while (!_kbhit()) {}
                move = _getch();

                // Try to make the move
                playerMoveCost = player.Move(move, enemy1, enemy2, gameOver);

                if (playerMoveCost >= 0) {
                    break;  // Exit loop once a valid move is successful
                }
                else {
                    cout << "Move is invalid! Try again." << endl;
                }
            }

            if (gameOver) {
                exit(0);
            }
            map.SetPlayerPos(player.GetX(), player.GetY());
            enemy1.Move(player.GetX(), player.GetY(), graph, playerMoveCost);
            enemy2.Move(player.GetX(), player.GetY(), graph, playerMoveCost);
            map.SetEnemyPos(0, enemy1.GetX(), enemy1.GetY());
            map.SetEnemyPos(1, enemy2.GetX(), enemy2.GetY());

            if (map.Collision()) {
                system("cls");
                map.Display();
                cout << "Game Over! The enemy caught you!" << endl;
                gameOver = true;
            }

            this_thread::sleep_for(chrono::milliseconds(1000));
        }


    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}

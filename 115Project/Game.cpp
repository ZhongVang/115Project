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
        else {
            filename = "Map5.txt";
        }

        // Initialize map and load the selected map
        Map map(0, 0);
        map.Load(filename);

        // Initialize graph
        Graph graph(map.GetWidth() * map.GetHeight());
        graph.convertM2G(map);

        // Get enemy positions from the map
        int enemy1X = map.GetEnemyX(0);
        int enemy1Y = map.GetEnemyY(0);
        int enemy2X = map.GetEnemyX(1);
        int enemy2Y = map.GetEnemyY(1);

        // Check if enemy positions are valid
        bool hasEnemy1 = (enemy1X != -1 && enemy1Y != -1);
        bool hasEnemy2 = (enemy2X != -1 && enemy2Y != -1);

        // Initialize player and only create enemies if their positions are valid
        Player player(map.GetPlayerX(), map.GetPlayerY(), map);
        Enemy enemy1 = hasEnemy1 ? Enemy(enemy1X, enemy1Y, map, graph) : Enemy(-1, -1, map, graph);
        Enemy enemy2 = hasEnemy2 ? Enemy(enemy2X, enemy2Y, map, graph) : Enemy(-1, -1, map, graph);

        bool gameOver = false;

        while (!gameOver) {
            bool playerMoved = false;
            bool forced = false;
            char move;
            int playerMoveCost = 0;

            system("cls");
            DisplayInstructions();

            map.SetPlayerPos(player.GetX(), player.GetY());

            // Set enemies on the map only if they exist
            if (hasEnemy1) {
                map.SetEnemyPos(0, enemy1.GetX(), enemy1.GetY());
            }
            if (hasEnemy2) {
                map.SetEnemyPos(1, enemy2.GetX(), enemy2.GetY());
            }

            if (map.Collision()) {
                system("cls");
                DisplayInstructions();
                map.Display();
                cout << "Game Over! The enemy caught you!" << endl;
                gameOver = playerMoved = true;
            }

            map.Display();

            while (!playerMoved) {
                cout << "Enter your move (w/a/s/d or space): " << endl;

                while (!_kbhit()) {}
                move = _getch();

                if (move == ' ') {
                    if (hasEnemy1) {
                        enemy1.ForceMove(player.GetX(), player.GetY(), graph);
                    }
                    if (hasEnemy2) {
                        enemy2.ForceMove(player.GetX(), player.GetY(), graph);
                    }
                    playerMoved = forced = true;
                }else{
                    playerMoveCost = player.Move(move, enemy1, enemy2, gameOver);
                    if (playerMoveCost >= 0) {
                        map.SetPlayerPos(player.GetX(), player.GetY());
                        playerMoved = true;
                    }
                    else {
                        cout << "Move is invalid, try again." << endl;
                    }
                }
            }
            if (map.Collision()) {
                system("cls");
                DisplayInstructions();
                map.Display();
                cout << "Game Over! The enemy caught you!" << endl;
                gameOver = playerMoved = true;
            }
            if (gameOver) {
                exit(0);
            }
            if (!forced) {
                if (hasEnemy1) {
                    enemy1.Move(player.GetX(), player.GetY(), graph, playerMoveCost);
                }
                if (hasEnemy2) {
                    enemy2.Move(player.GetX(), player.GetY(), graph, playerMoveCost);
                }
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

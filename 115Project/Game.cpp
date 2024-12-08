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
#include <Windows.h>
using namespace std;

static void DisplayInstructions() {
    cout << "You just robbed a bank, you've got to get out!" << endl;
    cout << "*The Officers will see you, don't get too close*" << endl;
    cout << "*Grass takes longer to get through, move wisely*" << endl;
    cout << "*Use the fog to your advantage and get to that plane!*" << endl;
    cout << "Controls: W/A/S/D/SPACE | Goal: GET TO THE GET-AWAY PLANE" << endl;
    cout << "-------------------------------------------------" << endl;
}

static void HandleCollision(Map& map, bool& gameOver) { // Checks map.Collision
    if (map.Collision()) {
        system("cls");
        DisplayInstructions();
        map.Display();
        cout << "Game Over! You're under ARREST!" << endl;
        gameOver = true;
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8); // For displaying
    try {
        string filename;
        int mapnum;

        cout << "Enter the map number (1-5): ";
        cin >> mapnum;
        if (mapnum < 1 || mapnum > 5) {
            cout << "Invalid map number. Defaulting to Map5." << endl;
            mapnum = 5;
        }
        filename = "Map" + to_string(mapnum) + ".txt";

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

        // Initialize player and enemies
        Player player(map.GetPlayerX(), map.GetPlayerY(), map);
        Enemy enemy1 = hasEnemy1 ? Enemy(enemy1X, enemy1Y, map, graph) : Enemy(-1, -1, map, graph);
        Enemy enemy2 = hasEnemy2 ? Enemy(enemy2X, enemy2Y, map, graph) : Enemy(-1, -1, map, graph);

        bool gameOver = false;

        while (!gameOver) {
            bool playerMoved = false;
            bool forced = false;
            char move;
            int playerMoveCost = 0;

            //Set player on map
            map.SetPlayerPos(player.GetX(), player.GetY());

            // Set enemies on the map only if they exist
            if (hasEnemy1) {
                map.SetEnemyPos(0, enemy1.GetX(), enemy1.GetY());
            }
            if (hasEnemy2) {
                map.SetEnemyPos(1, enemy2.GetX(), enemy2.GetY());
            }

            system("cls");
            DisplayInstructions();
            map.Display();

            while (!playerMoved) { // Repeatedly ask for input if player has not
                cout << "Enter your move (w/a/s/d or space): " << endl;

                while (!_kbhit()) {}
                move = _getch();

                if (move == ' ') { // Player inputs space, enemy moves towards player
                    if (hasEnemy1) { 
                        enemy1.ForceMove(player.GetX(), player.GetY(), graph);
                        map.SetEnemyPos(0, enemy1.GetX(), enemy1.GetY());
                    }
                    if (hasEnemy2) {
                        enemy2.ForceMove(player.GetX(), player.GetY(), graph);
                        map.SetEnemyPos(1, enemy2.GetX(), enemy2.GetY());
                    }

                    playerMoved = forced = true;

                    // Check collision after ForceMove
                    HandleCollision(map, gameOver);
                }
                else { // Player inputs w/a/s/d
                    playerMoveCost = player.Move(move, enemy1, enemy2, gameOver); 

                    if (playerMoveCost >= 0) {
                        map.SetPlayerPos(player.GetX(), player.GetY());
                        playerMoved = true;

                        // Check collision after the player moves
                        HandleCollision(map, gameOver);
                    }
                    else {
                        cout << "What're you thinking?! You're running outta time!" << endl;
                    }
                }
                // Check collision after enemies move 
                if (!gameOver && !forced) {
                    if (hasEnemy1) {
                        enemy1.Move(player.GetX(), player.GetY(), graph, playerMoveCost);
                        map.SetEnemyPos(0, enemy1.GetX(), enemy1.GetY());
                    }
                    if (hasEnemy2) {
                        enemy2.Move(player.GetX(), player.GetY(), graph, playerMoveCost);
                        map.SetEnemyPos(1, enemy2.GetX(), enemy2.GetY());
                    }
                    // Check collision after the enemies move
                    HandleCollision(map, gameOver);
                }
            }

            this_thread::sleep_for(chrono::milliseconds(300)); // For functionality
        }


        cout << "Thanks for playing!" << endl;

    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}

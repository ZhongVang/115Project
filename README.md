# Project Overview

## Introduction
A project required for Data Structures and Algorithms class. Project represents a 2D game where the player must escape two enemies taking the shortest path using Dijkstra's Algorithm to the player.

### Classes (.h and .cpp)
- Priority Queue
  - Used for Dijkstra's algorithm
  - Based on a heap

- Unit
  - Shared class for subclasses
  - Movement, Coordinates, Check for Validity of move
  - Player
    - Movement from w/a/s/d input
  - Enemy
    - Movement following shortest path (calculated in graph class)

- Graph
  - Converts Map dimensions to Graph
  - Inserting edges/paths between vertices
  - For calculating shortest path

- Map
  - Loads in map from .txt file
  - Contains types of Terrain
  - Getting cost of Terrain
  - Setting Player and Enemy positions

- Game
  - Main and Instructions for game
  - Handling of UTF-8 characters

### Maps
- Map1.txt
- Map2.txt
- Map3.txt
- Map4.txt
- Map5.txt

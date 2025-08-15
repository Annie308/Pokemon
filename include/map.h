#pragma once

#include <vector>
#include <iostream>
#include <deque>
#include <vector>
#include <random>

constexpr int MAP_WIDTH = 16;
constexpr int MAP_HEIGHT = 16;

extern std::vector<std::vector<int>> grid;

enum class FillDirection{
    UP,
    DOWN,
    LEFT,
    RIGHT
};


void generate_path(int playerY, int playerX);
bool isValidPath(int y, int x);
void generate_grass();
bool isEmptyNeighbour(int i, int j);



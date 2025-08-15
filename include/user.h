#pragma once

#include <iostream>
#include <vector>

enum class Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

extern std::vector<std::vector<int>> spawned_pokemon;      //store positions of already spawned pokemons

void userPos();
extern Direction direction;

extern int playerX;
extern int playerY;
extern bool pokemon_encounter;


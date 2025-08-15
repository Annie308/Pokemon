#pragma once

#include <iostream>
#include <vector>
#include <string>

void pokemon_inventory();

struct PokemonInventory{
    std::string name;
    int id;
    int level;
    std::string date_catched;
    std::string type;
    int stats;
    std::vector<std::string> moves;
};

extern std::vector<PokemonInventory> poke_inventories;
void read_pokemon_inventory();
void write_pokemon_inventory(std::string id);
PokemonInventory target_pokemon(std::string &name);
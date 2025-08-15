#pragma once

#include <iostream>
#include <SFML/Graphics.hpp>
#include <optional>
#include <random>
#include "inventory.h"

struct PokemonData{
    int id;
    std::string name;
    int base_experience;
    int height;
    int weight;
    std::vector<std::string> moves;
    float hp;
};

struct PokemonMoves{
    std::string name;
    std::string effect;
    int accuracy;
    int power;
    int pp;
    int level_learned_at;
};

extern PokemonData data;
extern PokemonMoves pokemon_moves;
extern std::vector<PokemonMoves> poke_moves;
extern std::mt19937 rgn;   

extern bool running;


void generate_pokemon_data(std::string biome);
void user_inputs();         //thread for inputs using "std::cin"
int move_choosen(int choice);

class MyPokemon;

class Pokemon{
public:
    Pokemon(int id, sf::Font &font);

    void draw(sf::RenderWindow &window);
    void update_hp();
    
    friend class MyPokemon;
    
private:
    sf::Texture texture;
    std::optional<sf::Sprite> sprite;
    std::optional<sf::Text> text;
    float hp;
};


class BattleMsg{
public:
    BattleMsg(sf::Font &font);

    void fight(std::string &pokemon_name);
    void to_fight();
    void draw(sf::RenderWindow &window);

    sf::Text text;
};

class MyPokemon{
public:
    MyPokemon(int id, sf::Font &font);

    void display_stats();
    void draw(sf::RenderWindow &window);
    void fight(Pokemon &pokemon);

    friend class Pokemon;

private:
    sf::Texture texture;
    std::optional<sf::Sprite> pokemon;
    std::optional<sf::Text> text;

private:
    float hp;
    PokemonInventory target_; 
};
#pragma once

#include <iostream>
#include <SFML/Graphics.hpp>
#include <optional>
#include <random>

struct PokemonData{
    int id;
    std::string name;
    int base_experience;
    int height;
    int weight;
    std::vector<std::string> moves;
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
extern std::mt19937 rgn;   


void generate_pokemon_data(std::string biome);

class Pokemon{
public:
    Pokemon(int id);

    void draw(sf::RenderWindow &window);

    sf::Texture texture;
    std::optional<sf::Sprite> sprite;
};

class BattleScreen{
public:
    BattleScreen(){

    }
};

class PokemonStats{
public:
    PokemonStats(int id, sf::Font &font);

    void draw(sf::RenderWindow &window);

    std::optional<sf::Text> text;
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
    MyPokemon();

    void draw(sf::RenderWindow &window);

    sf::Texture texture;
    std::optional<sf::Sprite> pokemon;
};
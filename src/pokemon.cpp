#include <iostream>
#include <SFML/Graphics.hpp>
#include <random>
#include <sstream>
#include <filesystem>
#include <nlohmann/json.hpp>
#include <fstream>

#include "data.h"
#include "render_map.h"
#include "pokemon.h"
#include "data.h"
#include "inventory.h"

std::mt19937 rgn(static_cast<unsigned>(time(nullptr)));   

void generate_pokemon_data(std::string biome) {        
    std::uniform_int_distribution<int> dist(1, 99);        //random number between 1 and 100
    int random_number = dist(rgn);

    //parse the biome data
    std::ifstream file("C:\\Users\\annie\\Documents\\CppProjects\\Pokemon\\assets\\biome_data.json");
    if (!file){
        std::cerr <<"cannot open file! "<<std::endl;
        return;
    }
    nlohmann::json j;
    file >> j;
    auto it = j[biome].begin();

    if (it!=j[biome].end()){
        int cumulative = 0;                             //generate based on weighted probability
        while (random_number > cumulative){
            cumulative += it.value();
            if (random_number <= cumulative){
                fetchData(it.key());
            break;
            } 
            ++it;
        }
    }
          
}

Pokemon::Pokemon(int id){
    auto it = pokemonTextures.find(id);
    if (it == pokemonTextures.end()){
        std::cerr <<"Cannot load pokemon texture! "<<std::endl;
    }
    sprite.emplace(it->second);
    sprite->setScale(sf::Vector2f(7,7));
    sprite->setPosition(sf::Vector2f(700, 0));
}

void Pokemon::draw(sf::RenderWindow &window){
    if (sprite){
        window.draw(*sprite);       //dereference the optional
    }
}

PokemonStats::PokemonStats(int id, sf::Font &font):text(font){

    text->setCharacterSize(40);
    text->setPosition(sf::Vector2f(900, 500));
    text->setFillColor(sf::Color::White);
    std::string str_poke_data = "Name: " + data.name + "\nBase XP: "+ std::to_string(data.base_experience) + "\nHeight: " + std::to_string(data.height) + "\nWeight: " + std::to_string(data.weight);
    text->setString(str_poke_data);
}

void PokemonStats::draw(sf::RenderWindow &window){
    window.draw(*text);
}

BattleMsg::BattleMsg(sf::Font &font): text(font){};

void BattleMsg::to_fight(){
    text.setCharacterSize(60);;
    text.setPosition(sf::Vector2f(5*config::GRID_SIZE, 14*config::GRID_SIZE));
    text.setString("Press 'F' to fight! ");
    text.setFillColor(sf::Color::White);
}

void BattleMsg::fight(std::string &pokemon_name){
    PokemonInventory target = target_pokemon(pokemon_name);     //returns poke_inventory for that pokemon
    std::cout<<"Available moves: ";
    std::string str_fight_msg = "678";

    int i=1;
    for (auto &move : target.moves){
        std::cout <<move;      
        fetchMoves(move);                 //returns pokemon_moves (move data for that pokemon)
        int damage = pokemon_moves.pp;
        std::cout<<i<<". "<<pokemon_moves.name<<"\nDamage: "<<damage<<"\nEffect: "<<pokemon_moves.effect<<"\nAccuracy: "<<pokemon_moves.accuracy<<"\nPower: "<<pokemon_moves.power<<std::endl;
        i++;
    }

    text.setString(str_fight_msg);
}

void BattleMsg::draw(sf::RenderWindow &window){
    window.draw(text);
}

MyPokemon::MyPokemon(){
    auto it = pokemonTextures.find(poke_inventories.front().id);        //find texture of first pokemon
    if (it == pokemonTextures.end()){
        std::cerr << "Cannot load texture! "<<std::endl;
        return;
    }

    pokemon.emplace(it->second);        //put the texture onto the sprite
    pokemon->setPosition(sf::Vector2f(0, 500));
    pokemon->setScale(sf::Vector2f(7,7));
}

void MyPokemon::draw(sf::RenderWindow &window){
    if (pokemon){
        window.draw(*pokemon);
    }
}



#pragma once

#include <iostream>
#include <SFML/Graphics.hpp>
#include <optional>
#include <map>

namespace config{
    const unsigned int SCREEN_WIDTH = 1200;
    const unsigned int SCREEN_HEIGHT = 1200;
    const int GRID_SIZE = 75;
    extern bool running;
}

enum class Screen{MAP, BATTLE};

enum class Biome{
    GRASS,
    FOREST,
    CAVE,
    WATER,
    VOLCANO,
    TOWER,
    SAFARI
};

extern Screen screen;
extern Biome biome;
extern std::map<std::string, sf::Texture> biomeTextures;
extern std::unordered_map<int, sf::Texture> pokemonTextures;

class Player{
public:
    Player(){
        player.setFillColor(sf::Color::Red);
        player.setSize(sf::Vector2f(config::GRID_SIZE,config::GRID_SIZE));
    };
    inline void draw(sf::RenderWindow &window){
        window.draw(player);
    }

    sf::RectangleShape player;
};

class Path{
public:
    sf::Sprite path;

    Path(sf::Texture &pathTexture):path(pathTexture){}

    void inline draw(sf::RenderWindow &window){
        window.draw(path);
    }
};

class Grass{
public:
    std::optional<sf::Sprite> grass;

    Grass(std::string biome_type, int i, int j){
        auto it = biomeTextures.find(biome_type);
        if (it==biomeTextures.end()){
            std::cerr <<"Cannot load biome texture! "<<std::endl;
        }
        grass.emplace(it->second);
        grass->setPosition(sf::Vector2f(j*config::GRID_SIZE, i*config::GRID_SIZE));
    }

    void inline draw(sf::RenderWindow &window){
        window.draw(*grass);
    }
};

class Unwalkable{
public:
    sf::Sprite unwalkable;

    Unwalkable(sf::Texture &unwalkableTexture): unwalkable(unwalkableTexture){}

    void inline draw(sf::RenderWindow &window){
        window.draw(unwalkable);
    }

};

extern std::vector<Unwalkable> unwalkables;
extern std::vector<Path> paths;
extern std::vector<std::optional<Grass>> grasses;
extern Player player;


void render();
void generate_map();
std::string biomeToString();
bool loadBiomeTextures();
bool loadPokemonTextures(int id);

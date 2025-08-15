#include "data.h"
#include "map.h"
#include "pokemon.h"
#include "render_map.h"
#include "user.h"
#include "utils.h"
#include "inventory.h"

#include <iostream>
#include <utility>
#include <SFML/Graphics.hpp>
#include <thread>
#include <chrono>
#include <optional>

bool config::running = true;
bool battling = false;

std::vector<Path> paths;
std::vector<std::optional<Grass>> grasses;
std::vector<Unwalkable> unwalkables;
std::optional<Pokemon> pokemon;
std::optional<MyPokemon> myPokemon;
std::optional<PokemonStats> pokemonStats;

Player player;

Screen screen = Screen::MAP;
Biome biome = Biome::CAVE;

sf::Texture pathTexture;
sf::Texture unwalkableTexture;
sf::Font font;

std::string biome_type;
std::string pokemon_name;
std::map<std::string, sf::Texture> biomeTextures;
std::unordered_map<int, sf::Texture> pokemonTextures;

std::string biomeToString(){
    switch (biome){
        case Biome::GRASS: return "grass";
        case Biome::CAVE: return "cave";
        case Biome::SAFARI: return "safari";
        case Biome::VOLCANO: return "volcano";
        case Biome::TOWER: return "tower";
        case Biome::WATER: return "water";
        case Biome::FOREST: return "forest";
    }
    return "grass";
}

bool loadBiomeTextures(){
    std::vector<std::string> biomes_struct = { "grass", "cave", "forest", "water", "safari", "tower", "volcano" };
    for (const auto& biome : biomes_struct) {
        sf::Texture grassTexture;
        std::string path = "C:\\Users\\annie\\Documents\\CppProjects\\Pokemon\\sprites\\sprites\\background\\" + biome + ".png";
        if (!grassTexture.loadFromFile(path)) {
            std::cerr << "Failed to load: " << path << "\n";
            return false;
        }
        biomeTextures[biome] = std::move(grassTexture);             //stores all the textures in one place so its only initialized once
    }
    return true;
}

bool loadPokemonTextures(int id){
    if (pokemonTextures.find(id) == pokemonTextures.end()){     //only load if not already loaded
        sf::Texture texture;
        std::string path = "C:\\Users\\annie\\Documents\\CppProjects\\Pokemon\\sprites\\sprites\\pokemon\\" + std::to_string(id) + ".png";
            if (!texture.loadFromFile(path)) {
                std::cerr << "Failed to load: " << path << "\n";
                return false;
            }
            pokemonTextures[id] = std::move(texture);       //move the pokemon texture in the map
    }
    return true; 
}
void generate_map(){ 
    std::string biome_type = biomeToString();

    for (int i=0; i<MAP_HEIGHT; i++){
        for (int j=0; j<MAP_WIDTH; j++){
            if (grid[i][j]==2){
                Path p(pathTexture);
                p.path.setPosition(sf::Vector2f(j*config::GRID_SIZE, i*config::GRID_SIZE));
                paths.push_back(p);
                continue;
            }
            if (grid[i][j]==3){
                grasses.emplace_back();
                grasses.back().emplace(biome_type, i,j);
                continue;
            }
            if (grid[i][j] ==1){
                player.player.setPosition(sf::Vector2f(j*config::GRID_SIZE, i*config::GRID_SIZE));
                continue;
            }
            if (grid[i][j] ==0){
                Unwalkable w(unwalkableTexture);
                w.unwalkable.setPosition(sf::Vector2f(j*config::GRID_SIZE, i*config::GRID_SIZE));
                unwalkables.push_back(w);
                continue;
            }
        }
    }
}

void render(){
    if (!pathTexture.loadFromFile("C:\\Users\\annie\\Documents\\CppProjects\\Pokemon\\sprites\\sprites\\background\\path.png")){
        std::cerr<<"Cannot load path texture! " <<std::endl;
    }

    if (!unwalkableTexture.loadFromFile("C:\\Users\\annie\\Documents\\CppProjects\\Pokemon\\sprites\\sprites\\background\\unwalkable.png")){
        std::cerr<<"Cannot load unwalkable texture! " <<std::endl;
    }

    if (!font.openFromFile("C:\\Users\\annie\\Documents\\CppProjects\\Pokemon\\Roboto.ttf")){
        std::cerr <<"Cannot load font." <<std::endl;
    }

    BattleMsg battleMsg(font);

   sf::RenderWindow window(sf::VideoMode(sf::Vector2u(config::SCREEN_WIDTH, config::SCREEN_HEIGHT)),"Pokemon");
   window.setFramerateLimit(60);
    while (config::running && window.isOpen()){
        while(auto event = window.pollEvent()){
            if (event ->is<sf::Event::Closed>()){
                config::running = false;
                break;
            }
            if (event->is<sf::Event::KeyPressed>()) {
                const auto& keyEvent = event->getIf<sf::Event::KeyPressed>();
                if (keyEvent->scancode == sf::Keyboard::Scancode::Up) {
                   direction = Direction::UP;
                }
                if (keyEvent->scancode == sf::Keyboard::Scancode::Down) {
                   direction = Direction::DOWN;
                }
                if (keyEvent->scancode == sf::Keyboard::Scancode::Left) {
                   direction = Direction::LEFT;
                }
                if (keyEvent->scancode == sf::Keyboard::Scancode::Right) {
                   direction = Direction::RIGHT;
                }

                if (screen==Screen::MAP){
                    userPos();                  //dont move when in battle
                }
                else if (screen==Screen::BATTLE){
                    if (keyEvent->scancode == sf::Keyboard::Scancode::Q){
                        screen = Screen::MAP;
                        battleMsg.to_fight();       //reset message
                        battling = false;
                        break;
                    }
                    if (keyEvent ->scancode == sf::Keyboard::Scancode::F){
                        battling = true;
                        read_pokemon_inventory();
                        int my_id=0;

                        if (!poke_inventories.empty()) {
                            my_id = poke_inventories[0].id;
                         }else{
                            std::cerr <<"cannot found id";
                            return;
                         } 

                        if (!loadPokemonTextures(my_id)){
                            std::cerr <<"cannot load texture";
                            return;
                        }
                        myPokemon.emplace();                  //create the myPokemon object with the texture
                        battleMsg.fight(data.name);      //display fight message

                        write_pokemon_inventory(std::to_string(data.id));     //catch pokemon
                    }
                }
            }
        }
        if (pokemon_encounter){
            screen = Screen::BATTLE;
            battleMsg.to_fight();               
            biome_type = biomeToString();           //get biome again and generate pokemon based on that
            generate_pokemon_data(biome_type);
            if (!loadPokemonTextures(data.id)){
                return;
            }
            pokemon.emplace(data.id);
            pokemonStats.emplace(data.id, font);
            pokemon_encounter =false;
        }

        if (!loadBiomeTextures()){
            return;
        }
        generate_map();

        window.clear();

        if (screen == Screen::MAP){
            for (auto &path:paths){
                path.draw(window);
            }
            for (auto &grass:grasses){
                grass->draw(window);
            }
            grasses.clear();
            for (auto &unwalkable: unwalkables){
                unwalkable.draw(window);
            }
            player.draw(window);
        }else if (screen == Screen::BATTLE){
            pokemon->draw(window);
            pokemonStats->draw(window);
            battleMsg.draw(window);
            if (battling){
                myPokemon->draw(window);
            }
        }
        window.display();
    }
}
#include <iostream>

#include "inventory.h"
#include "data.h"
#include "pokemon.h"
#include <sstream>
#include <filesystem>
#include <fstream>
#include <nlohmann/json.hpp>
#include <algorithm>

std::vector<PokemonInventory> poke_inventories;

std::string path = "C:\\Users\\annie\\Documents\\CppProjects\\Pokemon\\assets\\inventory.json";

void read_pokemon_inventory(){
    poke_inventories.clear();
    std::ifstream infile(path);

    if (!infile){
        std::cerr << "Cannot open inventory! "<<std::endl;
        return;
    }

    nlohmann::json inv_data = nlohmann::json::parse(infile);
    int i=1;

    std::vector<std::string> avail_moves;

    for (auto &[id, stats]: inv_data["pokemons"].items()){
        PokemonInventory p;
        p.name = stats["name"];
        p.id = stoi(id);
        p.stats = stats["stats"];
        p.level = stats["level"];
        p.hp = stats["hp"];
        for (auto &[level, moves]: stats["moves"]["level"].items()){
            if (p.level >= stoi(level)){      //level need for that move
                for (auto& m: moves){
                    avail_moves.push_back(m.get<std::string>());
                }
            }
        }
        p.moves = avail_moves;
        poke_inventories.push_back(p);
    }

    /*for (auto &inv: poke_inventories){
        std::cout << i<< ": "<<"\nName: "<<inv.name<<"\nID: "<<inv.id<<"\nLevel: "<<inv.level<<"\nStats: "<< inv.stats<<std::endl;
        for (auto &move: inv.moves){
            std::cout <<move<<" ";
        }
        i++;
    }*/
}

PokemonInventory target_pokemon(int id){
    for (auto &pokemon: poke_inventories){
        if (pokemon.id == id){
            return pokemon;
        }
    }
    return {};
}

void write_pokemon_inventory(std::string id){
    std::ifstream infile(path);

    if (!infile){
        std::cerr << "Cannot open inventory! "<<std::endl;
        return;
    }

    nlohmann::json inv_data = nlohmann::json::parse(infile);
    fetchData(id); 

        inv_data["pokemons"][id] = {
            {"name", data.name},
            {"id", stoi(id)},
            {"stats", data.base_experience},
            {"hp", data.hp},
            {"level", 1}
        };

        std::sort(data.moves.begin(), data.moves.end());                    //remove duplicates
        auto last = std::unique(data.moves.begin(), data.moves.end());        
        data.moves.erase(last, data.moves.end());  

        for (auto &move: data.moves){
            int level = learn_set[move];            //get level that moved is learned at

            if (level != 0){
                inv_data["pokemons"][id]["moves"]["level"][std::to_string(level)].emplace_back(move);
            }
        }

    std::ofstream outfile(path);
    if (!outfile){
        std::cerr << "Cannot open inventory for editing! "<<std::endl;
        return;
    }

    outfile << inv_data.dump(4);
    outfile.close();

}
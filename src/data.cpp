#include <iostream>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <string>
#include <unordered_map>

#include "data.h"
#include "pokemon.h"

//Token: fhUDNHZYPdLPF0nGWtDRzgi58kfSjEI3UFbT0vGtkneaIhrvbQ3SBAQ6jzusOKb2

PokemonData data;
PokemonMoves pokemon_moves;
std::unordered_map<std::string, int> learn_set;

void fetchData(std::string num){
    if (!learn_set.empty()){learn_set.clear();}

    auto response = cpr::Get(cpr::Url{"https://pokeapi.co/api/v2/pokemon/" + num + "/"});
    if (response.status_code == 200){
        nlohmann::json j = nlohmann::json::parse(response.text);
        data.id = j["id"];
        data.name = j["name"];
        data.base_experience = j["base_experience"];
        data.height = j["height"];
        data.weight = j["weight"];

        for (auto &[i, stat]: j["stats"].items()){
            if (stat["stat"]["name"].get<std::string>() == "hp"){
                data.hp = stat["base_stat"];
            }
        }

        std::cout<<data.hp<<std::endl;

        for (auto &[moves, stats]: j["moves"].items()){
            std::string move_name = stats["move"]["name"];
            data.moves.push_back(move_name);                    //all possible moves

            for (auto &[details, level]: stats["version_group_details"].items()){           //learn_set (moves + level)
                if (level["move_learn_method"]["name"] == "level-up"){
                    learn_set.insert({move_name, level["level_learned_at"].get<int>()});
                }
            }
        }
        
    }else{
        std::cerr << "Error fetching pokemon data: " << response.error.message << std::endl;
    }
}

void fetchMoves(std::string id){
    auto moves = cpr::Get(cpr::Url{"https://pokeapi.co/api/v2/move/" + id +"/"});

    if (moves.status_code == 200){
        nlohmann::json moves_data = nlohmann::json::parse(moves.text);
        pokemon_moves.power = moves_data["power"].is_null() ? 0:moves_data["power"].get<int>();
        pokemon_moves.name = moves_data["name"];
        pokemon_moves.pp = moves_data["pp"].is_null() ? 0:moves_data["pp"].get<int>();
        pokemon_moves.accuracy = moves_data["accuracy"].is_null() ?0: moves_data["accuracy"].get<int>();
        pokemon_moves.effect = moves_data["effect_entries"][0]["short_effect"];

        std::cerr << "Error fetching moves data: " << moves.error.message << std::endl;
    }

}

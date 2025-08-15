#include <iostream>
#include <conio.h>
#include <thread>
#include <vector>

#include "map.h"
#include "user.h"
#include "utils.h"
#include "pokemon.h"
#include "render_map.h"

Direction direction;

int newPlayerX, newPlayerY;

int playerDy=0;
int playerDx=0;
int playerX=0;
int playerY=0; 
int oldGridVal=2;  

bool pokemon_encounter = false;

std::vector<std::vector<int>> spawned_pokemon(MAP_HEIGHT, std::vector<int>(MAP_WIDTH, 0)); 

void userPos(){
    if (direction == Direction::UP){
        playerDy = -1;
        playerDx =0;
    }
    if (direction == Direction::DOWN){
        playerDy = 1;
        playerDx =0;
    }
    if (direction == Direction::LEFT){
        playerDx = -1;
        playerDy = 0;
    }
    if(direction == Direction::RIGHT){
        playerDx = 1;
        playerDy = 0;
    }

    grid[playerY][playerX] = oldGridVal;

    newPlayerX = playerX + playerDx;
    newPlayerY = playerY + playerDy;

    if (newPlayerX>= 0 && newPlayerX <MAP_WIDTH && newPlayerY >= 0 && newPlayerY < MAP_HEIGHT){
        if (grid[newPlayerY][newPlayerX] ==2 || grid[newPlayerY][newPlayerX] == 3){      //walking on path/grass

        if (grid[newPlayerY][newPlayerX] == 3 && spawned_pokemon[newPlayerY][newPlayerX] != 1){ //if player is on grass and a pokemon didn't already spawn there
            std::uniform_int_distribution<int> spawn_dist(0,10);
            if (spawn_dist(rgn) == 0 && screen == Screen::MAP){       //10% chance of pokemon spawning on each grid
                pokemon_encounter = true;
                spawned_pokemon[newPlayerY][newPlayerX] = 1;
                return;
            }
        }

        oldGridVal = grid[newPlayerY][newPlayerX]; //store the next current tile value

        grid[newPlayerY][newPlayerX] = 1;
        playerX = newPlayerX;
        playerY = newPlayerY;
        }
    }
    else{
        switch (direction) {
            case Direction::RIGHT:
                if (newPlayerX >= MAP_WIDTH - 1) playerX = 0;
                break;

            case Direction::LEFT:
                if (newPlayerX <= 0) playerX = MAP_WIDTH - 1;
                break;

            case Direction::DOWN:
                if (newPlayerY >= MAP_HEIGHT - 1) playerY = 0;
                break;

            case Direction::UP:
                if (newPlayerY <= 0) playerY = MAP_HEIGHT - 1;
                break;
        }
        generate_path(playerY, playerX);
        generate_grass();
        return;
    }

    playerDx=0;
    playerDy=0;
} 
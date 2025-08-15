#include <iostream>
#include <vector>
#include <deque>
#include <random>
#include <stack>

#include "map.h"
#include "user.h"
#include "utils.h"
#include "render_map.h"


std::vector<std::vector<int>> grid(MAP_HEIGHT, std::vector<int>(MAP_WIDTH, 0)); // Initialize the grid with zeros

std::stack<std::pair<int, int>> pathStack; 
std::deque<std::pair<int, int>> grassQueue;

std::vector <FillDirection> fillDirections = {
    FillDirection::UP,
    FillDirection::DOWN,
    FillDirection::LEFT,
    FillDirection::RIGHT
};

bool isValidPath(int y, int x){         //count the neighouring cells to see if they are already paths. if too much dont fill
    int count =0;

    if (x > 0 && grid[y][x-1] == 2) count++;
    if (x < MAP_WIDTH-1 && grid[y][x+1] ==2) count++;
    if (y > 0 && grid[y-1][x]==2) count++;
    if (y < MAP_HEIGHT-1 && grid[y+1][x] ==2) count++;
    return count < 2;                                       //only return true if less than 2 neighbours are paths
}

void generate_path(int playerY, int playerX){ 

    for (int i=0; i< MAP_HEIGHT; i++){
        for (int j=0; j<MAP_WIDTH; j++){
            grid[i][j] = 0; //reset the grid
        }
    }
    while(!pathStack.empty()){
        pathStack.pop();
    }
    pathStack.push({playerY, playerX});     //initial player position

    int iterations =0;

    while (!pathStack.empty()){ 
        auto [y, x] = pathStack.top();
        pathStack.pop();

        if (x < 0 || y < 0 || x >= MAP_WIDTH || y>=MAP_HEIGHT) continue;  

        if (!isValidPath(y, x)) continue; //check if the path is valid
        
        if (grid[y][x] != 0) continue; //check if the cell is already filled

        shuffle(fillDirections.begin(), fillDirections.end(), rgn);     

        for (FillDirection dir : fillDirections){        //randomly changes the order of the directions to fill the path
            switch (dir){
                case FillDirection::UP:
                    pathStack.push({y-1, x});
                    break;
                case FillDirection::DOWN:
                    pathStack.push({y+1, x});
                    break;
                case FillDirection::LEFT:
                    pathStack.push({y, x-1});
                    break;
                case FillDirection::RIGHT:
                    pathStack.push({y, x+1});
                    break;
            }
        }
        iterations ++;
        grid[y][x] = 2; 

        if ((x == 0 || y == 0 || x == MAP_WIDTH - 1 || y == MAP_HEIGHT - 1) && iterations > 50) {
            break;
        }

    }

    grid[playerY][playerX] = 1; //set player position to 1

    paths.clear();
    unwalkables.clear();
}

bool isEmptyNeighbour(int i, int j){
    if (i >0 && grid[i-1][j]==0) return true; 
    if (i < MAP_HEIGHT-1 && grid[i+1][j]==0) return true; 
    if (j > 0 && grid[i][j-1]==0) return true; 
    if (j < MAP_WIDTH-1 && grid[i][j+1]==0) return true; 
    return false; 
}

void generate_grass(){
    std::uniform_int_distribution<int> biome_dist(0, 99);
    int rand_biome = biome_dist(rgn);

    if (rand_biome >= 0 && rand_biome < 23){           //choose the biome
        biome = Biome::GRASS;
    }
    if (rand_biome >= 23 && rand_biome < 38){
        biome = Biome::FOREST;
    }
    if (rand_biome >= 38 && rand_biome < 53){
        biome = Biome::CAVE;
    }
    if (rand_biome >= 53 && rand_biome < 68){
        biome = Biome::TOWER;
    }
    if (rand_biome >= 68  && rand_biome < 83){
        biome = Biome::WATER;
    }
    if (rand_biome >= 83 && rand_biome < 93){
        biome = Biome::SAFARI;
    }
    if (rand_biome >= 93 && rand_biome < 100){
        biome = Biome::VOLCANO;
    }

    std::vector <std::pair<int, int>> path_index;
    std::vector <std::pair<int, int>> grass_seed;
    std::uniform_int_distribution<int> patch_dist(3, 6);          //randomly choose between 3-6 patches of grass
    int grass_num = patch_dist(rgn);

    for (int i=0; i<MAP_HEIGHT; i++){
        for (int j=0; j< MAP_WIDTH; j++){
            if (grid[i][j]==2 && isEmptyNeighbour(i,j)){        //stores edges of path  (make sure there is at least one empty neighbour)
                path_index.emplace_back(i, j);
            }
        }
    }

    for (int i=0; i<grass_num; i++){
        std::uniform_int_distribution<int> grass_dist(0, path_index.size()-1);
        int grass_seed_index = grass_dist(rgn);
        grass_seed.push_back(path_index[grass_seed_index]);             //stores the index of the grass seed
        path_index.erase(path_index.begin()+grass_seed_index);
    }

    for (auto [i,j]: grass_seed){
        if (i > 0 && grid[i-1][j]==0) grassQueue.push_back({i-1, j});
        if (i < MAP_HEIGHT-1 && grid[i+1][j]==0) grassQueue.push_back({i+1, j});
        if (j > 0 && grid[i][j-1]==0) grassQueue.push_back({i, j-1});
        if (j < MAP_HEIGHT-1 && grid[i][j+1]==0) grassQueue.push_back({i, j+1});        //store cells adjacent to the path
    }

    int fillCount = 0;
    std::uniform_int_distribution<int> fillCountdist(100, 150);         //choose filll size (avoid bald patches)
    int maxFill = fillCountdist(rgn);

    while (!grassQueue.empty()&& fillCount<maxFill){
        auto [y, x] = grassQueue.front();  
        grassQueue.pop_front();

        if (x < 0 || y < 0 || x >= MAP_WIDTH || y>=MAP_HEIGHT) continue;     //check bounds
        if (grid[y][x]!=0) continue;                                           //only fill empty cells

        grassQueue.push_back({y+1, x});
        grassQueue.push_back({y-1, x});
        grassQueue.push_back({y, x+1});
        grassQueue.push_back({y, x-1});

        grid[y][x] = 3;
        fillCount ++;

    }

    grasses.clear();
    
    for (int i=0; i< MAP_HEIGHT; i++){
        for (int j=0; j<MAP_WIDTH; j++){
            spawned_pokemon[i][j] = 0; 
        }
    }
}


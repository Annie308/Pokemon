#include <iostream>
#include <thread>

#include "data.h"
#include "pokemon.h"
#include "map.h"
#include "user.h"
#include "utils.h"
#include "render_map.h"   
#include "inventory.h" 

int main(){ 
    read_pokemon_inventory();
    generate_path(0,0);
    generate_grass();
    render();
    return 0;
}
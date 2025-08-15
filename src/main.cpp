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
    write_pokemon_inventory("13");
    generate_path(0,0);
    generate_grass();
    render();
    return 0;
}
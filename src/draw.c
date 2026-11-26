#include "draw.h"


void draw_sprite(const metasprite_t* sprite, uint8_t base_tile, uint8_t base_prop, uint8_t base_sprite, uint8_t grid_x, uint8_t grid_y){

    move_metasprite_ex(sprite, base_tile, base_prop, base_sprite, (grid_x * 16) + OFFSET_X, (grid_y * 16) + OFFSET_Y);

}



#ifndef DRAW_HEADER
#define DRAW_HEADER

#include <gb/gb.h>
#include <gbdk/metasprites.h>

#define OFFSET_X 16 // hardware offset 8 + pivot offset 8
#define OFFSET_Y 24 // hardware offset 16 + pivot offset 8

extern void draw_sprite(const metasprite_t* sprite, uint8_t base_tile, uint8_t base_prop, uint8_t base_sprite, uint8_t grid_x, uint8_t grid_y);

#endif
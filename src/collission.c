#include <gb/gb.h>
#include "room.h"

unsigned char collission_map[ROOM_W * ROOM_H] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                                                1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 
                                                1, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                                                1, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                                                1, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                                                1, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                                                1, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                                                1, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                                                1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

void set_collission_map(uint8_t x, uint8_t y, uint8_t n){
    collission_map[y * ROOM_W + x] = n;
}

uint8_t get_collission_value(uint8_t x, uint8_t y){
    return collission_map[y * ROOM_W + x];
}
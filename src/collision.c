#include "collision.h"

unsigned char collision_map[ROOM_W * ROOM_H] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                                                1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 
                                                1, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                                                1, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                                                1, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                                                1, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                                                1, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                                                1, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                                                1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

void set_collision_map(uint8_t x, uint8_t y, uint8_t n){
    collision_map[y * ROOM_W + x] = n;
}

uint8_t get_collision_value(uint8_t x, uint8_t y){
    return collision_map[y * ROOM_W + x];
}
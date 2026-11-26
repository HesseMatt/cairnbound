#ifndef COLLISION_HEADER
#define COLLISION_HEADER

#include "room.h"
#include <gb/gb.h>

#define COL_TYPE_EMPTY 0
#define COL_TYPE_WALL 1
#define COL_TYPE_ENEMY 2
#define COL_TYPE_DOOR 3
#define COL_TYPE_CAIRN 4

extern unsigned char collision_map[ROOM_W * ROOM_H];

extern void set_collision_map(uint8_t x, uint8_t y, uint8_t n);

extern uint8_t get_collision_value(uint8_t x, uint8_t y);

#endif
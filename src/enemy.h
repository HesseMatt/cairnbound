#ifndef ENEMY_HEADER
#define ENEMY_HEADER

#include <gb/gb.h>
#include "enemies.h"
#include "draw.h"

#define SPRITES_PER_FIGURE 2 // hardware sprites (OAM slots) used by one figure
#define FIRST_ENEMY_SLOT SPRITES_PER_FIGURE // the player takes the first slots, enemies follow


typedef struct {
    uint8_t grid_pos_x;
    uint8_t grid_pos_y;
    uint8_t enemy_type;
} Enemy;

extern void init_enemies(void);

extern void draw_enemy(uint8_t x, uint8_t y, uint8_t n, uint8_t enemy_idx);

extern void draw_enemies(void);

extern void add_enemy_col(void);

#endif
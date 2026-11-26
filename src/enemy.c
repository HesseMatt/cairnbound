#include "enemy.h"
#include "player.h"
#include "collision.h"

#define MAX_ENEMY_COUNT 5

uint8_t enemy_count = 2;

Enemy enemy_list[MAX_ENEMY_COUNT];

void init_enemies(void){
    // Static list for now
    enemy_list[0].grid_pos_x = 5;
    enemy_list[0].grid_pos_y = 5;
    enemy_list[0].enemy_type = enemy_slime;

    enemy_list[1].grid_pos_x = 3;
    enemy_list[1].grid_pos_y = 4;
    enemy_list[1].enemy_type = enemy_bat;
}

void draw_enemy(uint8_t x, uint8_t y, uint8_t n, uint8_t enemy_idx){
    draw_sprite(enemies_metasprites[n], player_TILE_COUNT, 0, FIRST_ENEMY_SLOT + (enemy_idx * SPRITES_PER_FIGURE), x, y );
}

void draw_enemies(void){
    uint8_t i;
    for(i = 0; i < enemy_count; i++){
        draw_enemy(enemy_list[i].grid_pos_x, enemy_list[i].grid_pos_y, enemy_list[i].enemy_type, i);
    }
}

void add_enemy_col(void){
    uint8_t i;
    for(i = 0; i < enemy_count; i++){
        set_collision_map(enemy_list[i].grid_pos_x, enemy_list[i].grid_pos_y, COL_TYPE_ENEMY);
    }
}
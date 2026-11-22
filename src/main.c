#include <gb/gb.h>
#include "tileset.h"
#include "room_01.h"
#include "player.h"
#include "enemies.h"
#include "collission.h"

#define OFFSET_X 16 // hardware offset 8 + pivot offset 8
#define OFFSET_Y 24 // hardware offset 16 + pivot offset 8

#define NUM_META_TILES 8 // number of meta tiles of each row
#define NUM_HARDWARE_TILES (tileset_WIDTH / 8) // numer of hardware-tiles for each map row

uint8_t lastDraw;

void draw_metatile(uint8_t n, uint8_t x, uint8_t y){
    uint8_t row = n / NUM_META_TILES; // metatile row in the sheet
    uint8_t col = n % NUM_META_TILES; // metatile column in the sheet

    // a metatile row is 2 hardware rows high, each hardware row has NUM_HARDWARE_TILES entries
    uint8_t index = (row * 2 * NUM_HARDWARE_TILES) + (col * 2);

    set_bkg_tile_xy(x, y, tileset_map[index]); // left-up
    set_bkg_tile_xy(x+1, y, tileset_map[index + 1]); // right-up
    set_bkg_tile_xy(x, y+1, tileset_map[index + NUM_HARDWARE_TILES]); // down-left
    set_bkg_tile_xy(x+1, y+1, tileset_map[index + NUM_HARDWARE_TILES + 1]); // down-right
}

void draw_player(uint8_t x, uint8_t y){
    lastDraw = move_metasprite_ex(player_metasprites[0], player_TILE_ORIGIN, 0, 0, (x * 16) + OFFSET_X, (y * 16) + OFFSET_Y);
}

void draw_enemy(uint8_t x, uint8_t y, uint8_t n){
    move_metasprite_ex(enemies_metasprites[n], player_TILE_COUNT, 0, lastDraw, (x * 16) + OFFSET_X, (y * 16) + OFFSET_Y);
}

void main(void) {
    
    SHOW_BKG;

    SHOW_SPRITES;

    SPRITES_8x16;

    uint8_t player_grid_pos_x, player_grid_pos_y, new_x, new_y;
    uint8_t enemy_grid_pos_x, enemy_grid_pos_y;

    set_bkg_data(tileset_TILE_ORIGIN, tileset_TILE_COUNT, tileset_tiles);

    set_sprite_data(0, player_TILE_COUNT, player_tiles);
    set_sprite_data(player_TILE_COUNT, enemies_TILE_COUNT, enemies_tiles);
    
    uint8_t x, y;

    for (y = 0; y < ROOM_H; y++) {
        for (x = 0; x < ROOM_W; x++) {
            draw_metatile(room_01[y * ROOM_W + x], x*2, y*2);
        }
    }    

    player_grid_pos_x = 2;
    player_grid_pos_y = 1;

    enemy_grid_pos_x = 5;
    enemy_grid_pos_y = 5;

    // Init collission map special fields
    set_collission_map(enemy_grid_pos_x, enemy_grid_pos_y, COL_TYPE_ENEMY); // Add collision for enemy
    set_collission_map(2, 0, COL_TYPE_DOOR); // Add collision door
    set_collission_map(7, 6, COL_TYPE_CAIRN); // Add collision cairn

    draw_enemy(enemy_grid_pos_x, enemy_grid_pos_y, enemy_slime);

    draw_player(player_grid_pos_x, player_grid_pos_y);

    uint8_t keys, prev = 0, new, action;

    while(1){

        action = 0;

        keys = joypad();
        new  = keys & ~prev;

        new_x = player_grid_pos_x;
        new_y = player_grid_pos_y;

        if(new & J_RIGHT){
            new_x = player_grid_pos_x + 1;
            new_y = player_grid_pos_y;
            action = 1;
        }else if(new & J_LEFT){
            new_x = player_grid_pos_x - 1;
            new_y = player_grid_pos_y;
            action = 1;
        }else if(new & J_DOWN){
            new_x = player_grid_pos_x;
            new_y = player_grid_pos_y + 1;
            action = 1;
        }else if(new & J_UP){
            new_x = player_grid_pos_x;
            new_y = player_grid_pos_y - 1;
            action = 1;
        }

        if(action == 1){
            if(get_collission_value(new_x, new_y) == COL_TYPE_EMPTY){
                player_grid_pos_x = new_x;
                player_grid_pos_y = new_y;
                draw_player(player_grid_pos_x, player_grid_pos_y);
            }
            
        }

        draw_enemy(enemy_grid_pos_x, enemy_grid_pos_y, enemy_slime);

        prev = keys;

        wait_vbl_done();

    }
}
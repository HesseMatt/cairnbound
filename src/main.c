#include <gb/gb.h>
#include "tileset.h"
#include "room_01.h"
#include "player.h"
#include "enemy.h"
#include "collision.h"
#include "draw.h"

#define NUM_META_TILES (tileset_WIDTH / 16) // number of metatiles per row in the tileset sheet
#define NUM_HARDWARE_TILES (tileset_WIDTH / 8) // number of hardware tiles for each map row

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
    draw_sprite(player_metasprites[0], player_TILE_ORIGIN, 0, 0, x, y );
}

void main(void) {
    
    SHOW_BKG;

    SHOW_SPRITES;

    SPRITES_8x16;

    uint8_t player_grid_pos_x, player_grid_pos_y, new_x, new_y;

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

    // Init collision map special fields
    set_collision_map(2, 0, COL_TYPE_DOOR); // Add collision door
    set_collision_map(7, 6, COL_TYPE_CAIRN); // Add collision cairn

    init_enemies();

    draw_player(player_grid_pos_x, player_grid_pos_y);

    draw_enemies();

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
            if(get_collision_value(new_x, new_y) == COL_TYPE_EMPTY){
                player_grid_pos_x = new_x;
                player_grid_pos_y = new_y;
                draw_player(player_grid_pos_x, player_grid_pos_y);
            }
            
        }

        draw_enemies();

        prev = keys;

        wait_vbl_done();

    }
}
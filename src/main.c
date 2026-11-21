#include <gb/gb.h>
#include "tileset.h"
#include "room_01.h"
#include "player.h"

#define OFFSET_X 16 // hardware offset 8 + pivot offset 8
#define OFFSET_Y 24 // Hhardware offset 16 + pivot offset 8

void draw_metatile(uint8_t n, uint8_t x, uint8_t y){
    set_bkg_tile_xy(x, y, tileset_map[2*n]);
    set_bkg_tile_xy(x+1, y, tileset_map[(2*n)+1] );
    set_bkg_tile_xy(x, y+1, tileset_map[(2*n)+8] );
    set_bkg_tile_xy(x+1, y+1, tileset_map[(2*n)+ 9] );
}

void draw_player(uint8_t x, uint8_t y){
    move_metasprite_ex(player_metasprites[0], player_TILE_ORIGIN, 0, 0, (x * 16) + OFFSET_X, (y * 16) + OFFSET_Y);
}

void main(void) {
    
    SHOW_BKG;

    SHOW_SPRITES;

    SPRITES_8x16;

    uint8_t player_grid_pos_x, player_grid_pos_y;

    set_bkg_data(tileset_TILE_ORIGIN, tileset_TILE_COUNT, tileset_tiles);

    set_sprite_data(player_TILE_ORIGIN, player_TILE_COUNT, player_tiles);
    
    uint8_t x, y;

    for (y = 0; y < ROOM_H; y++) {
        for (x = 0; x < ROOM_W; x++) {
            draw_metatile(room_01[y * ROOM_W + x], x*2, y*2);
        }
    }

    player_grid_pos_x = 2;
    player_grid_pos_y = 1;

    draw_player(player_grid_pos_x, player_grid_pos_y);

    uint8_t keys, prev = 0, new, action;

    while(1){

        action = 0;

        keys = joypad();
        new  = keys & ~prev;

        if(new & J_RIGHT){
            player_grid_pos_x = player_grid_pos_x + 1;
            action = 1;
        }else if(new & J_LEFT){
            player_grid_pos_x = player_grid_pos_x - 1;
            action = 1;
        }else if(new & J_DOWN){
            player_grid_pos_y = player_grid_pos_y + 1;
            action = 1;
        }else if(new & J_UP){
            player_grid_pos_y = player_grid_pos_y - 1;
            action = 1;
        }

        if(action == 1){
            draw_player(player_grid_pos_x, player_grid_pos_y);
        }
        
        prev = keys;

        wait_vbl_done();

    }
}
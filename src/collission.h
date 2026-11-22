#ifndef collission
#define collission

#define COL_TYPE_EMPTY 0
#define COL_TYPE_WALL 1
#define COL_TYPE_ENEMY 2
#define COL_TYPE_DOOR 3
#define COL_TYPE_CAIRN 4

extern unsigned char  collission_map[ROOM_W * ROOM_H];

extern void set_collission_map(uint8_t x, uint8_t y, uint8_t n);

extern uint8_t get_collission_value(uint8_t x, uint8_t y);

#endif
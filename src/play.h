#ifndef WICK_PLAY
#define WICK_PLAY
#include "game.h"
#include "fight.h"

enum {TITLE,HOME,PLAY,LOOT,PAUSE,OPTIONS,DEAD,STORY,END,BOOK,GUIDE,QUIT,VAULT};
enum {RELIQUARY,HUNT,BAZAAR,SPRING,GUARDIAN,CRYPT};
extern u8 state, cursor, region, variant, cleared, left, right, crack, boss, hold, tap, age, door, offers[3], cost, last, page, flash;
extern u16 tick, steps;
extern u8 wave;
void reinforce(void) BANKED;
extern u8 bg[360],attr[360];

void scene(u8 region_id,u8 variant_id);
void put(u8 x,u8 y,u8 tile,u8 pal);
void word(u8 x,u8 y,const char *s,u8 pal);
void center(u8 y,const char *s,u8 pal);
void number(u8 x,u8 y,u16 value,u8 digits,u8 pal);
void blit(void);
void show(void);
void init_video(void);
void render(void) BANKED;
void room(void) BANKED;
void exits(void) BANKED;
void draw_panel(void) BANKED;
void loop(void) BANKED;
void layout(void) BANKED;
void draw_loot(void) BANKED;
void award(u8 slot) BANKED;
#define INK 6
#define GOLD 7
#define CHAR(c) ((c)+128)
#endif

#ifndef WICK_GAME
#define WICK_GAME
#include <stdint.h>
#ifdef __SDCC
#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>
#include "sound.h"
#else
#define BANKED
#endif
typedef uint8_t u8;
typedef uint16_t u16;
typedef struct {
    u16 seen, best;
    u8 music, sound, wins, colors, secrets, endings, deaths, unlocked;
} Profile;
typedef struct {
    u16 seed, relics, rng, score;
    u8 active, depth, hp, maxhp, weapon, cash, hard, route, keys, flawless, rerolls, visited;
} Run;
extern Profile profile;
extern Run run;
void load_game(void) BANKED;
void save_game(void) BANKED;
#endif

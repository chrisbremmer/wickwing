#ifndef WICK_FIGHT_H
#define WICK_FIGHT_H
#include <stdint.h>
#ifdef __SDCC
#include <gb/gb.h>
#else
#define BANKED
#define J_RIGHT 1u
#define J_LEFT 2u
#define J_UP 4u
#define J_DOWN 8u
#define J_A 16u
#define J_B 32u
#endif

enum {
    R_FLINT, R_HONEY, R_GALE, R_ASH, R_CHOIR, R_PEARL, R_SPUR, R_OIL,
    R_FANG, R_GLASS, R_RIME, R_MICA, R_SILK, R_THORN, R_SUN, R_CROWN
};

typedef struct {
    uint8_t x,y,type;
} Wall;

/* Exact locked aim without divisions or floating point. */
typedef struct {
    uint8_t major,minor,error,vertical;
} Line;

typedef struct {
    uint8_t x,y,life;
    int8_t dx,dy;
    Line line;
    uint8_t bounce;
} Shot;

typedef struct {
    uint8_t x,y,type,hp,maxhp;
    int8_t dx,dy;
    uint8_t pose,flash,phase;
    uint8_t state,timer,cycle,stun,burn;
    uint8_t lift,nova;
    Line line;
} Foe;

typedef struct {
    uint8_t x,y,hp,maxhp,weapon;
    int8_t dx,dy;
    uint8_t dash,cd,inv,heat,attack,crit,freeze,shake,alive,sfx;
    uint16_t relics;
    Foe e[3];
    Shot shot[4],needle;
    Wall wall[3];
    uint8_t difficulty,clock,lock,shield,drains,combo;
    uint8_t hits,returning,buffera,bufferb,brushed;
} Fight;

extern Fight f;
/* Caller sets hp, maxhp, weapon, relics and each foe and wall's x,y,type.
   Coordinates are centers. Type zero means unused.
   Difficulty flags 1 elite, 2 eclipse, and bits 2-3 region (0 to 2). */
void fight_start(uint16_t seed,uint8_t difficulty) BANKED;
void fight_tick(uint8_t held,uint8_t pressed) BANKED;
#endif

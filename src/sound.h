#ifndef SOUND_H
#define SOUND_H
#include <gb/gb.h>
#include <stdint.h>

enum {
    SONG_TITLE, SONG_HOME, SONG_JADE, SONG_KILN, SONG_GLASS, SONG_BOSS,
    SONG_DEATH, SONG_VICTORY, SONG_COUNT
};
enum {
    FX_MENU = 1, FX_DASH, FX_IGNITE, FX_HOOK, FX_NEEDLE, FX_CLAW, FX_HIT,
    FX_CRIT, FX_HURT, FX_WARN, FX_KILL, FX_PRIZE, FX_SECRET, FX_DOOR,
    FX_BUY, FX_BOSS, FX_COUNT
};

void music(uint8_t song) BANKED;
void sfx(uint8_t effect) BANKED;
void sound_tick(void) BANKED;
#endif

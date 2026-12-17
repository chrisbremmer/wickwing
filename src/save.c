#pragma bank 4
#include "game.h"

Profile profile;
Run run;

// Two independent records in cart RAM bank 0. On power loss only the
// previously older record can be half-written. Commit byte goes last.
enum { VALID = 0xa5, VERSION = 1, CRC_OFFSET = 38, SIZE = 40 };
static volatile u8 *const slot[2] = {
    (volatile u8 *)0xa000, (volatile u8 *)0xa100
};
static u16 generation;
static u8 next_slot;
static u8 image[SIZE];

static void put16(u8 i, u16 value) {
    image[i] = (u8)value;
    image[i + 1] = value >> 8;
}

static u16 get16(u8 i) {
    return image[i] | ((u16)image[i + 1] << 8);
}

// CRC-16/CCITT-FALSE, polynomial 0x1021. Include sequence + schema.
static u16 checksum(void) {
    static const u16 table[] = {
        0x0000,0x1021,0x2042,0x3063,0x4084,0x50a5,0x60c6,0x70e7,
        0x8108,0x9129,0xa14a,0xb16b,0xc18c,0xd1ad,0xe1ce,0xf1ef
    };
    u16 crc = 0xffff;
    for (u8 i = 1; i < CRC_OFFSET; ++i) {
        crc ^= (u16)image[i] << 8;
        crc = (crc << 4) ^ table[crc >> 12];
        crc = (crc << 4) ^ table[crc >> 12];
    }
    return crc;
}

static u8 valid(void) {
    if (image[0] != VALID || image[1] != 'W' || image[2] != 'K' ||
        image[3] != VERSION || get16(CRC_OFFSET) != checksum()) return 0;
    if (image[10] > 1 || image[11] > 1 || image[26] > 1) return 0;
    // Offset 37 was reserved in older saves. Zero remains a valid
    // no-oath run, and 1..3 refer to Flame, Ghost and Blood.
    if (image[37] > 3) return 0;
    if (image[26] && (image[27] > 14 || !image[28] ||
        image[28] > image[29] || image[29] > 18 || image[30] > 2 ||
        image[32] > 1 || image[33] > 5)) return 0;
    return 1;
}

static void restore(void) {
    generation = get16(4);
    profile.seen = get16(6);
    profile.best = get16(8);
    profile.music = image[10];
    profile.sound = image[11];
    profile.wins = image[12];
    profile.colors = image[13];
    profile.secrets = image[14];
    profile.endings = image[15];
    profile.deaths = image[16];
    profile.unlocked = image[17];
    run.seed = get16(18);
    run.relics = get16(20);
    run.rng = get16(22);
    run.score = get16(24);
    run.active = image[26];
    run.depth = image[27];
    run.hp = image[28];
    run.maxhp = image[29];
    run.weapon = image[30];
    run.cash = image[31];
    run.hard = image[32];
    run.route = image[33];
    run.keys = image[34];
    run.flawless = image[35];
    run.rerolls = image[36];
    run.visited = image[37];
}

void load_game(void) BANKED {
    u8 found = 0;
    ENABLE_RAM;
    SWITCH_RAM(0);
    for (u8 s = 0; s < 2; ++s) {
        const volatile u8 *src = slot[s];
        for (u8 i = 0; i < SIZE; ++i) image[i] = src[i];
        if (!valid()) continue;
        // Modulo comparison keeps the newest record across 0xffff -> 0.
        u16 delta = get16(4) - generation;
        if (found && (!delta || delta >= 0x8000u)) continue;
        restore();
        next_slot = s ^ 1;
        found = 1;
    }
    DISABLE_RAM;
    if (!found) {
        for (u8 i = 0; i < SIZE; ++i) image[i] = 0;
        image[10] = image[11] = 1;
        restore();
        next_slot = 0;
    }
}

void save_game(void) BANKED {
    image[1] = 'W';
    image[2] = 'K';
    image[3] = VERSION;
    put16(4, ++generation);
    put16(6, profile.seen);
    put16(8, profile.best);
    image[10] = profile.music;
    image[11] = profile.sound;
    image[12] = profile.wins;
    image[13] = profile.colors;
    image[14] = profile.secrets;
    image[15] = profile.endings;
    image[16] = profile.deaths;
    image[17] = profile.unlocked;
    put16(18, run.seed);
    put16(20, run.relics);
    put16(22, run.rng);
    put16(24, run.score);
    image[26] = run.active;
    image[27] = run.depth;
    image[28] = run.hp;
    image[29] = run.maxhp;
    image[30] = run.weapon;
    image[31] = run.cash;
    image[32] = run.hard;
    image[33] = run.route;
    image[34] = run.keys;
    image[35] = run.flawless;
    image[36] = run.rerolls;
    image[37] = run.visited;
    put16(CRC_OFFSET, checksum());

    volatile u8 *dst = slot[next_slot];
    ENABLE_RAM;
    SWITCH_RAM(0);
    dst[0] = 0;
    for (u8 i = 1; i < SIZE; ++i) dst[i] = image[i];
    dst[0] = VALID;
    DISABLE_RAM;
    next_slot ^= 1;
}

#pragma bank 4
#include "game.h"

// Each row has a chord, a rhythm and a melody. The opening D-G-A-Bb
// lantern call changes mode as colors return. Zero lets a note decay.
enum {
    _,
    C3,Db3,D3,Eb3,E3,F3,Gb3,G3,Ab3,A3,Bb3,B3,
    C4,Db4,D4,Eb4,E4,F4,Gb4,G4,Ab4,A4,Bb4,B4,
    C5,Db5,D5,Eb5,E5,F5,Gb5,G5,Ab5,A5,Bb5,B5,
    C6,Db6,D6,Eb6,E6,F6,Gb6,G6,Ab6,A6,Bb6,B6
};
static const u16 periods[] = {
    0,
    44,157,263,363,457,547,631,711,786,856,923,986,
    1046,1102,1155,1205,1253,1297,1339,1379,1417,1452,1486,1517,
    1547,1575,1602,1627,1650,1673,1694,1714,1732,1750,1767,1783,
    1798,1812,1825,1837,1849,1860,1871,1881,1890,1899,1907,1915
};
enum { MAJ, MIN, SEVEN, SUS, DOR, LYD };
static const u8 intervals[][5] = {
    {7,12,16,19,21}, {7,12,15,19,22}, {7,12,16,19,22},
    {7,12,17,19,24}, {7,12,15,19,21}, {7,12,16,19,18}
};
typedef struct {
    u8 root, chord, pattern, melody[16];
} Measure;
enum { LAMP, SPARK, HUSH, TEA, WIND, FLIGHT, GLIDE, TURN, PRESS, ANVIL,
       MIRROR, FALL, HUNT, RUSH, CRASH, END };
typedef struct {
    char harp[17], low[17], skin[17];
} Rhythm;
// Harp uses chord members 1..5. Bass plays root, fifth, octave.
// Noise articulates tick, brush, drum, rim and low boom.
static const Rhythm rhythms[] = {
    {"2.3.4.5.4.3.", "1.....2.....", "......2....."},
    {"213.454.3.1.", "1...2.3..2..", "3..1..4..11."},
    {"..2...3...4.", "1...........", "............"},
    {"1..3.24..3.5", "1.....2..3..", "1..1..2..1.."},
    {"..1.2.3..4..5.4.", "1.....2.3.......", "3...1...2...1..."},
    {"..2..3.4..3..1.3", "1..2..3.1..2..3.", "5.1.4..13.1.4.1."},
    {"3...4.5..4.3.2.1", "1..3..2.1...2.3.", "3.1.4.113..14.2."},
    {"..4.3.2..1.3.4.5", "1..2..3.1..3.2..", "3.1.4..134.41442"},
    {"1.23..1.43..", "1..1..2..1..", "51.4.13.14.."},
    {"2.1.2.1.345.", "1.31.21.31.2", "3.143.1.3414"},
    {"2.453.4.3.1.", "1.....3..2..", "2..1..1..1.."},
    {"4.5.3.21.2..", "1..2..3.....", "1.11..2..2.."},
    {"1.21.31.4.1.31.2", "1..1..3...2..3..", "5.13.141..5.14.1"},
    {"2.42.32.4.2.12.1", "1.31.21.3.1.31.2", "31.4.13.114.14.1"},
    {"2..4..5.4.3.21..", "1..3..2...1..2..", "5..4..3.4.4.4142"},
    {"2.3.4...........", "1...............", "2..............."}
};

// WICKWING. The first six beats leave room for the lit windows.
static const Measure lantern[] = {
    {G3, MIN,LAMP,{D4,_,G4,_,A4,Bb4,_,_,_,A4,_,G4}},
    {Eb3,MAJ,LAMP,{F4,_,_,_,G4,_,Eb4,_,_,_,_,_}},
    {Bb3,MAJ,LAMP,{D4,_,F4,_,Bb4,_,D5,_,_,C5,Bb4,_}},
    {D3,SEVEN,HUSH,{A4,_,_,_,_,_,_,_,D4,_,Gb4,_}},
    {G3, MIN,SPARK,{G4,_,D5,_,E5,F5,_,_,D5,_,Bb4,_}},
    {C3, MAJ,SPARK,{G4,_,_,_,_,A4,C5,_,_,_,_,_}},
    {Eb3,MAJ,SPARK,{Bb4,_,G4,_,F4,G4,_,_,_,Bb4,C5,_}},
    {D3,SEVEN,LAMP,{D5,_,_,_,_,_,A4,_,_,Gb4,_,_}},
    {G3, MIN,SPARK,{D4,_,G4,_,A4,Bb4,_,_,D5,_,C5,_}},
    {F3, MAJ,SPARK,{A4,_,_,_,G4,F4,_,_,C5,_,A4,_}},
    {Eb3,MAJ,LAMP,{G4,_,_,_,Bb4,_,F4,_,_,_,Eb4,_}},
    {D3, SUS,HUSH,{D4,_,_,_,_,_,_,_,_,_,_,_}}
};

// Tea on the landing. A slower major answer to the call.
static const Measure hearth[] = {
    {Bb3,MAJ,TEA,{F4,_,_,D4,_,_,Bb4,_,A4,G4,_,_}},
    {F3,MAJ,HUSH,{F4,_,_,_,_,_,C4,_,_,_,_,_}},
    {G3,MIN,TEA,{D4,_,G4,_,A4,Bb4,_,_,_,_,_,_}},
    {Eb3,MAJ,TEA,{G4,_,_,F4,_,Eb4,_,_,_,_,_,_}},
    {C3,MIN,TEA,{Eb4,_,_,_,_,G4,C5,_,_,_,_,_}},
    {F3,SEVEN,TEA,{A4,_,_,_,_,F4,Eb4,_,_,F4,_,_}},
    {Bb3,MAJ,LAMP,{D4,_,_,_,_,_,_,_,F4,_,D4,_}},
    {Bb3,MAJ,HUSH,{Bb3}}
};

// Green weather. A syncopated 4/4 with a Dorian sixth.
static const Measure jade[] = {
    {G3,DOR,FLIGHT,{G4,_,_,D5,_,_,C5,_,_,Bb4,_,A4,_,_,G4,_}},
    {C3,MAJ,FLIGHT,{E4,_,G4,_,_,_,_,_,_,G4,A4,_,C5,_,_,_}},
    {F3,MAJ,GLIDE,{A4,_,_,C5,_,_,A4,_,_,G4,_,F4,_,_,G4,_}},
    {D3,MIN,TURN,{A4,_,_,_,_,_,F4,_,_,_,_,_,D4,_,F4,_}},
    {G3,DOR,FLIGHT,{G4,_,_,D5,_,_,C5,_,_,Bb4,_,A4,_,_,G4,_}},
    {C3,MAJ,GLIDE,{E4,_,_,G4,_,_,C5,_,_,_,_,D5,_,_,E5,_}},
    {Bb3,MAJ,GLIDE,{F5,_,D5,_,_,_,Bb4,_,_,G4,_,_,_,D5,C5,_}},
    {F3,MAJ,TURN,{A4,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_}},
    {C3,MAJ,WIND,{C5,_,_,_,E5,_,_,_,_,_,D5,_,C5,_,_,_}},
    {G3,MIN,WIND,{Bb4,_,_,_,_,_,_,_,G4,_,_,A4,_,_,Bb4,_}},
    {F3,MAJ,GLIDE,{C5,_,_,_,_,_,F4,_,_,A4,_,_,_,C5,_,_}},
    {D3,MIN,GLIDE,{D5,_,_,_,_,_,_,_,C5,_,_,A4,_,_,_,_}},
    {G3,DOR,FLIGHT,{D4,_,G4,_,A4,Bb4,_,_,_,_,G4,_,_,F4,E4,_}},
    {C3,MAJ,FLIGHT,{C4,_,_,G4,_,_,E4,_,_,C5,_,A4,_,_,G4,_}},
    {Bb3,MAJ,FLIGHT,{F4,_,_,D5,_,_,Bb4,_,_,C5,_,_,D5,_,_,_}},
    {D3,SEVEN,TURN,{A4,_,_,_,_,_,Gb4,_,_,_,_,_,D4,_,Gb4,_}}
};

// Mouths of clay. Compound hammer strokes against a Phrygian tread.
static const Measure kiln[] = {
    {D3,MIN,PRESS,{D4,D4,_,_,Eb4,_,D4,_,_,A3,_,_}},
    {Eb3,MAJ,PRESS,{Bb3,_,_,_,G4,_,_,_,F4,Eb4,_,_}},
    {D3,MIN,PRESS,{D4,D4,_,_,F4,_,A4,_,_,G4,_,_}},
    {C3,MIN,ANVIL,{Eb4,_,_,_,_,_,_,_,C4,Eb4,F4,_}},
    {D3,MIN,PRESS,{D4,D4,_,_,Eb4,_,D4,_,_,A3,_,_}},
    {Bb3,MAJ,PRESS,{Bb3,_,_,_,D4,_,F4,_,_,Bb4,_,_}},
    {G3,MIN,ANVIL,{G4,_,_,_,_,F4,Eb4,_,_,D4,_,_}},
    {A3,SEVEN,ANVIL,{Db4,_,_,_,_,_,A3,_,_,_,_,_}},
    {G3,MIN,LAMP,{D5,_,_,_,Bb4,_,G4,_,_,_,_,_}},
    {Eb3,MAJ,PRESS,{Eb4,_,_,_,_,_,F4,_,G4,_,_,_}},
    {Bb3,MAJ,LAMP,{D4,_,_,_,_,_,F4,_,_,D5,_,_}},
    {A3,SEVEN,ANVIL,{Db5,_,_,_,_,_,A4,_,_,_,_,_}},
    {D3,MIN,ANVIL,{D5,D5,_,_,Eb5,_,D5,_,_,A4,_,_}},
    {Eb3,MAJ,ANVIL,{Bb4,_,_,_,_,G4,_,_,Bb4,C5,_,_}},
    {C3,MIN,PRESS,{G4,_,_,_,Eb4,_,C4,_,_,_,_,_}},
    {A3,SEVEN,PRESS,{A3,_,_,_,_,_,Db4,_,_,_,_,_}}
};

// Sleepless stars. An open fourth turns sharp on the silver stairs.
static const Measure glass[] = {
    {F3,LYD,MIRROR,{A4,_,B4,C5,_,_,_,_,_,_,G4,_}},
    {G3,MAJ,FALL,{D5,_,_,_,_,_,_,_,B4,_,_,_}},
    {E3,MIN,MIRROR,{G4,_,A4,B4,_,_,_,_,_,_,E4,_}},
    {A3,MIN,FALL,{C5,_,_,_,_,_,_,_,_,_,_,_}},
    {F3,LYD,MIRROR,{A4,_,B4,C5,_,_,_,_,D5,_,E5,_}},
    {G3,MAJ,FALL,{B4,_,_,_,_,_,_,_,G4,_,A4,_}},
    {C3,MAJ,MIRROR,{E4,_,G4,B4,_,_,_,_,_,C5,_,_}},
    {C3,SUS,HUSH,{G4,_,_,_,_,_,_,_,_,_,_,_}},
    {D3,MIN,SPARK,{A4,_,_,_,_,_,_,D5,C5,_,A4,_}},
    {E3,MIN,SPARK,{B4,_,_,_,_,_,_,E5,D5,_,B4,_}},
    {F3,LYD,MIRROR,{C5,_,_,_,A4,_,G4,_,_,_,F4,_}},
    {G3,MAJ,FALL,{D4,_,_,_,_,_,_,_,_,_,_,_}},
    {A3,MIN,MIRROR,{E4,_,A4,_,B4,C5,_,_,E5,_,_,_}},
    {E3,MIN,MIRROR,{B4,_,_,_,_,G4,_,_,B4,_,_,_}},
    {D3,MIN,FALL,{A4,_,_,_,_,_,F4,_,_,_,D4,_}},
    {G3,MAJ,HUSH,{G4,_,_,_,_,_,_,_,_,_,_,_}}
};

// The false dawn. The same lantern call flipped upside down, 3+3+4+3+3.
static const Measure crown[] = {
    {G3,MIN,HUNT,{D5,_,_,G4,_,_,Gb4,_,_,_,F4,_,_,D4,_,_}},
    {Eb3,MAJ,HUNT,{Eb4,_,_,_,_,_,G4,_,_,_,Bb4,_,_,A4,_,_}},
    {C3,MIN,HUNT,{D5,_,_,G4,_,_,F4,_,_,_,Eb4,_,_,C4,_,_}},
    {D3,SEVEN,CRASH,{D4,_,_,_,_,_,Gb4,_,_,_,A4,_,C5,A4,_,_}},
    {G3,MIN,RUSH,{D5,_,_,G4,_,_,Gb4,_,_,_,F4,_,_,D4,_,_}},
    {Eb3,MAJ,RUSH,{Eb4,_,_,_,_,_,Bb4,_,_,_,G4,_,_,Eb4,_,_}},
    {A3,SEVEN,HUNT,{E4,_,_,G4,_,_,A4,_,_,_,Db5,_,_,Bb4,_,_}},
    {D3,SEVEN,CRASH,{A4,_,_,_,_,_,_,_,_,_,D4,_,Gb4,A4,_,_}},
    {Eb3,MAJ,WIND,{Bb4,_,_,_,_,_,G4,_,_,_,Eb4,_,_,Bb4,_,_}},
    {F3,MAJ,WIND,{C5,_,_,_,_,_,A4,_,_,_,F4,_,_,C5,_,_}},
    {G3,MIN,HUNT,{D5,_,_,_,_,_,F5,_,_,_,D5,_,_,C5,_,_}},
    {G3,MIN,CRASH,{Bb4,_,_,_,_,_,G4,_,_,_,_,_,_,_,_,_}},
    {C3,MIN,RUSH,{G4,_,_,Eb5,_,_,D5,_,_,_,C5,_,_,Bb4,_,_}},
    {G3,MIN,RUSH,{G4,_,_,D5,_,_,C5,_,_,_,Bb4,_,_,A4,_,_}},
    {Eb3,MAJ,HUNT,{G4,_,_,Bb4,_,_,Eb5,_,_,_,G5,_,_,Eb5,_,_}},
    {D3,SEVEN,CRASH,{Gb5,_,_,_,_,_,D5,_,_,_,A4,_,_,Gb4,_,_}}
};

// Drip. The same notes fall in reverse.
static const Measure ash[] = {
    {G3,MIN,HUSH,{Bb4,_,A4,_,G4,_,_,_,_,_,D4,_}},
    {Eb3,MAJ,HUSH,{Eb4,_,_,_,_,_,_,_,_,_,D4,_}},
    {G3,MIN,END,{G3}}
};

// A thousand lamps. The minor third of the first call finally opens.
static const Measure dawn[] = {
    {G3,MAJ,SPARK,{D4,_,G4,_,A4,B4,_,_,D5,_,_,_}},
    {C3,MAJ,SPARK,{E5,_,_,_,D5,C5,_,_,_,_,G4,_}},
    {A3,MIN,SPARK,{A4,_,C5,_,_,_,E5,_,_,_,D5,C5}},
    {D3,MAJ,SPARK,{D5,_,_,_,_,_,A4,_,_,_,Gb4,_}},
    {G3,MAJ,LAMP,{D4,_,G4,_,A4,B4,_,_,D5,_,_,_}},
    {C3,MAJ,LAMP,{G5,_,_,_,_,_,E5,_,_,_,_,_}},
    {D3,SUS,LAMP,{D5,_,_,C5,_,_,B4,_,_,A4,_,_}},
    {G3,MAJ,END,{G4}}
};

typedef struct {
    const Measure *bars;
    u8 count, width, tick, swing, duty, env;
} Track;
#define TRACK(name, width, tick, swing, duty, env) \
    {name, sizeof(name)/sizeof(Measure), width, tick, swing, duty, env}
static const Track tracks[SONG_COUNT] = {
    TRACK(lantern,12,10,0,0x80,0x65),
    TRACK(hearth,12,12,0,0x40,0x56),
    TRACK(jade,16,7,1,0x40,0x64),
    TRACK(kiln,12,7,0,0x80,0x73),
    TRACK(glass,12,9,0,0x00,0x55),
    TRACK(crown,16,6,0,0x80,0x74),
    TRACK(ash,12,8,0,0x40,0x65),
    TRACK(dawn,12,8,0,0x80,0x76)
};
static const u8 reed[] = {
    0x89,0xcd,0xee,0xcb,0x99,0xac,0xdf,0xed,
    0xa8,0x64,0x32,0x35,0x66,0x53,0x22,0x46
};
static const u8 percussion[][2] = {
    {0x23,0x21},{0x34,0x32},{0x55,0x61},{0x37,0x52},{0x64,0x71}
};

// High priority cues can interrupt or outlive attack sounds. Only the
// plucked voice and metal percussion are borrowed. Melody and bass stay.
typedef struct {
    u8 priority, length, pulse, env, hiss, volume, notes[5];
} Effect;
static const Effect effects[FX_COUNT] = {
    {0},
    {1,3,0x40,0x61,0,0,{D5,G5}},                    // menu
    {3,3,0x00,0x51,0x34,0x83,{G4,D5}},              // dash
    {6,3,0x40,0x92,0x24,0x63,{G4,D5,G5,Bb5}},       // ignite
    {1,2,0x00,0x51,0x43,0x51,{G4,D4}},              // hook
    {1,2,0x40,0x51,0x13,0x31,{D5,A5}},              // needle
    {1,2,0x80,0x61,0x54,0x52,{A3,D4,A3}},           // claw
    {2,2,0x80,0x81,0x36,0x72,{D4,G3}},              // hit
    {4,3,0x40,0x91,0x45,0x92,{G5,D5,G3}},           // crit
    {7,4,0x80,0x92,0x62,0xa2,{Eb4,D4,A3,Ab3}},      // hurt
    {5,3,0x00,0x71,0x2c,0x31,{Gb5,G5}},             // warn
    {3,3,0x40,0x71,0x56,0x71,{G4,Bb4,D5}},          // kill
    {8,4,0x40,0x83,0x25,0x42,{D5,G5,A5,Bb5,D6}},    // prize
    {8,5,0x00,0x83,0x17,0x33,{D5,Bb5,G5,C6,D6}},    // secret
    {2,4,0x80,0x61,0x65,0x62,{D3,A3,D4}},           // door
    {6,4,0x40,0x82,0x1a,0x41,{B5,G5,D6}},           // buy
    {8,5,0x80,0x93,0x67,0x95,{G3,Gb3,G3,D4,G3}}     // boss
};

static u8 ready, current, audible, measure, column, clock_left, bass_gate;
static u8 effect, fx_pos, fx_clock, second_pass, urgent;

static void setup_apu(void) {
    NR52_REG = 0x80;
    NR50_REG = 0x77;
    NR51_REG = 0xff;
    NR10_REG = 0;
    NR30_REG = 0;
    for (u8 i=0; i<16; ++i) AUD3WAVE[i] = reed[i];
    NR30_REG = 0x80;
    current = 255;
    ready = 1;
}

static void hush(void) {
    if (!effect) NR12_REG = NR42_REG = 0;
    NR22_REG = NR32_REG = 0;
    bass_gate = audible = 0;
}

void music(u8 song) BANKED {
    if (!ready) setup_apu();
    if (song < SONG_COUNT && song == current && song < SONG_DEATH) return;
    hush();
    current = song;
    second_pass = urgent = 0;
    clock_left = column = measure = 0;
}

static void pluck(u8 n, u8 duty, u8 env) {
    u16 p = periods[n];
    NR11_REG = duty;
    NR12_REG = env;
    NR13_REG = (u8)p;
    NR14_REG = 0x80 | (p >> 8);
}

static void noise(u8 freq, u8 env) {
    NR42_REG = env;
    NR43_REG = freq;
    NR44_REG = 0x80;
}

static void next_fx_note(void) {
    const Effect *e = &effects[effect];
    if (fx_pos >= 5 || !e->notes[fx_pos]) {
        effect = 0;
        return;
    }
    pluck(e->notes[fx_pos++], e->pulse, e->env);
    fx_clock = e->length;
}

void sfx(u8 id) BANKED {
    // The guardian roars on phase change. Jump to the high refrain and
    // accelerate, even when effects are turned off independently.
    if (id == FX_BOSS && current == SONG_BOSS && !urgent) {
        urgent = 1;
        measure = 12;
        column = clock_left = 0;
    }
    if (!profile.sound || !id || id >= FX_COUNT) return;
    if (!ready) setup_apu();
    const Effect *e = &effects[id];
    if (e->priority < effects[effect].priority) return;
    effect = id;
    fx_pos = 0;
    if (e->volume) noise(e->hiss, e->volume);
    next_fx_note();
}

void sound_tick(void) BANKED {
    if (!ready) return;
    if (effect) {
        if (!profile.sound) {
            effect = 0;
            NR12_REG = NR42_REG = 0;
        } else if (!--fx_clock) next_fx_note();
    }

    if (!profile.music || current >= SONG_COUNT) {
        if (audible) hush();
        return;
    }
    if (bass_gate && !--bass_gate) NR32_REG = 0;
    if (clock_left) {
        --clock_left;
        return;
    }
    const Track *song = &tracks[current];
    if (measure == song->count) {
        if (current >= SONG_DEATH) {
            current = 255;
            hush();
            return;
        }
        second_pass ^= 1;
        measure = 0;
    }
    audible = 1;
    const Measure *m = &song->bars[measure];
    const Rhythm *r = &rhythms[m->pattern];
    u8 beat = (column & 1) ? song->tick - song->swing : song->tick + song->swing;
    if (urgent) --beat;
    u8 n = m->melody[column];
    if (n) {
        u16 p = periods[n];
        // At the repeat a narrower reed takes the melody, over a
        // wider counterline with raised inner voices.
        NR21_REG = second_pass ? 0x00 : song->duty;
        NR22_REG = n > E5 ? 0x54 : song->env;
        NR23_REG = (u8)p;
        NR24_REG = 0x80 | (p >> 8);
    }
    // The wavetable plays one octave lower for the same period.
    n = r->low[column];
    if (n >= '1') {
        u16 p = periods[m->root + (n == '3' ? 12 : n == '2' ? 7 : 0)];
        NR32_REG = n == '3' ? 0x60 : 0x40;
        NR33_REG = (u8)p;
        NR34_REG = 0x80 | (p >> 8);
        bass_gate = m->pattern == END || m->pattern == HUSH ? 36 : beat + 5;
    }
    if (!effect) {
        n = r->harp[column];
        if (n >= '1') {
            u8 harp = m->root + intervals[m->chord][n - '1'];
            if (second_pass && n <= '2') harp += 12;
            pluck(harp, second_pass ? 0x80 : 0x40, 0x32);
        }
        n = r->skin[column];
        if (n >= '1') noise(percussion[n-'1'][0],percussion[n-'1'][1]);
    }
    clock_left = beat - 1;
    if (++column == song->width) {
        column = 0;
        ++measure;
    }
}

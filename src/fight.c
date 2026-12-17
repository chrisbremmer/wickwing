#ifdef __SDCC
#pragma bank 2
#include "sound.h"
#else
enum {
    FX_MENU = 1, FX_DASH, FX_IGNITE, FX_HOOK, FX_NEEDLE, FX_CLAW, FX_HIT,
    FX_CRIT, FX_HURT, FX_WARN, FX_KILL, FX_PRIZE, FX_SECRET, FX_DOOR,
    FX_BUY, FX_BOSS
};
#endif
#include "fight.h"

Fight f;
#define HAS(id) (f.relics & (1u << (id)))
#define NEAR(a,b,d) ((uint8_t)((a)-(b)+(d)) <= (uint8_t)((d)+(d)))
#define BOSS(e) ((e)->type >= 7)
#define HARD (f.difficulty & 2u)
#define ELITE (f.difficulty & 1u)
/* Bits 4 and 5 of difficulty hold the oath. Zero preserves old saves. */
#define OATH (f.difficulty & 0x30u)
enum { FLAME=0x10, GHOST=0x20, BLOOD=0x30 };
#define DEC(t) if(t) --(t)
#define CUE(id) if(!f.sfx) f.sfx = (id)
enum { PURSUIT, AIM, RUSH, REST };

static uint8_t dist(uint8_t x, uint8_t y) {
    return x > y ? x - y : y - x;
}

static int8_t dir(uint8_t from, uint8_t to) {
    if (from == to) return 0;
    return from < to ? 1 : -1;
}

/* Axis-separated collisions. Walkers and charges move at most four pixels. */
static uint8_t blocked(uint8_t x,uint8_t y,uint8_t r) {
    Wall *w = f.wall;
    for (; w != f.wall + 3; ++w) {
        if (w->type == 1 && NEAR(x,w->x,r) && NEAR(y,w->y,r)) return 1;
    }
    return 0;
}

static void walk(int8_t dx,int8_t dy) {
    uint8_t t = f.x + dx;
    if (dx && t >= 14 && t <= 146 && !blocked(t,f.y,13)) f.x = t;
    t = f.y + dy;
    if (dy && t >= 38 && t <= 130 && !blocked(f.x,t,13)) f.y = t;
}

static void stride(Foe *e,int8_t dx,int8_t dy) {
    uint8_t t = e->x + dx;
    uint8_t r = BOSS(e) ? 13 : 6;
    if (dx && t >= 8+r && t <= 152-r && !blocked(t,e->y,7+r)) e->x = t;
    t = e->y + dy;
    if (dy && t >= 32+r && t <= 136-r && !blocked(e->x,t,7+r)) e->y = t;
}

static void ignite(void) {
    if (!f.heat) {
        f.heat = 1;
        f.sfx = FX_IGNITE;
    }
}

static void wound(Foe *e,uint8_t dmg) {
    if (e->hp > dmg) {
        e->hp -= dmg;
        e->flash = 4;
    } else {
        e->type = 0;
        e->hp = 0;
        --f.alive;
        f.sfx = FX_KILL;
    }
}

static void pulse(uint8_t damage,Foe *exclude) {
    Foe *e;
    for (e = f.e; e != f.e+3; ++e) {
        if (e != exclude && e->type) {
            /* Choir carries Ash to every secondary target. */
            if (exclude && HAS(R_CHOIR) && HAS(R_ASH)) e->burn = 64;
            wound(e,damage);
        }
    }
}

static void hurt(uint8_t dmg) {
    if (f.inv || !f.alive || !f.hp) return;
    f.inv = 45;
    f.shake = 6;
    f.freeze = 3;
    f.sfx = FX_HURT;
    if (f.shield) {
        f.shield = 0;
        /* Pearl + Thorn clears the full hostile volley as the ward breaks. */
        if (HAS(R_THORN)) {
            Shot *s;
            for (s=f.shot;s!=f.shot+4;++s) s->life = 0;
        }
    }
    else {
        if (HAS(R_GLASS)) ++dmg;
        f.hp = f.hp > dmg ? f.hp - dmg : 0;
        /* Keep the damage cue. The lit weapon and HUD signal the counter. */
        if (OATH == BLOOD && f.hp) f.heat = 1;
    }
    if (HAS(R_THORN)) pulse(5,0);
}

/* All splash/burn/dash damage bypasses primary effects to bound chains. */
static void hit(Foe *e) {
    uint8_t hot = f.heat;
    uint8_t damage = f.weapon ? 2 : 3;
    if (HAS(R_FLINT)) ++damage;
    if (HAS(R_GLASS)) damage += 3;
    if (OATH == BLOOD && f.hp <= (f.maxhp>>1)) damage += 3;
    if (f.heat) {
        f.heat = 0;
        f.crit = 1;
        damage += HAS(R_SUN) ? 12 : 6;
        f.shake = 4;
        f.freeze = 3;
        if (HAS(R_ASH)) {
            /* Rime cashes out unfinished burn ticks before the next ignition. */
            if (HAS(R_RIME)) damage += (e->burn+15u)>>4;
            e->burn = 64;
        }
        /* Merge Flame and Choir into one secondary strike per enemy. */
        if (OATH == FLAME) {
            damage += 2;
            pulse(HAS(R_CHOIR) ? 6 : 2,e);
        } else if (HAS(R_CHOIR)) pulse(4,e);
        if (HAS(R_RIME)) e->stun = BOSS(e) ? 8 : 32;
        if (HAS(R_FANG) && f.hp && f.drains && f.hp < f.maxhp) {
            ++f.hp;
            --f.drains;
        }
        f.sfx = FX_CRIT;
    } else {
        /* The lightest weapon starts at two, so the minimum is one. */
        if (OATH == GHOST) --damage;
        /* Late bosses brace during windup and attack. A lit strike ignores it. */
        if (e->type>=8 && e->pose==1) damage=(damage+1)>>1;
        /* The knight turns its shield away during recovery. */
        if (e->type == 4 && e->pose != 2 &&
            (e->line.vertical ? dir(e->y,f.y) == e->dy : dir(e->x,f.x) == e->dx)) damage = 1;
        if (!f.freeze) f.freeze = 1;
        if (f.sfx != FX_CRIT && f.sfx != FX_KILL && f.sfx != FX_HURT) f.sfx = FX_HIT;
    }
    wound(e,damage);
    if (!e->type) {
        if (hot && HAS(R_CROWN)) f.heat = 1;
    } else if (!BOSS(e) && f.weapon == 0) {
        stride(e,f.dx+f.dx,f.dy+f.dy);
    }
}

static uint8_t in_arc(Foe *e) {
    uint8_t r = f.weapon == 0 ? 27 : 18;
    uint8_t back = BOSS(e) ? 12 : 6;
    if (BOSS(e)) r += 7;
    if (!NEAR(f.x,e->x,r) || !NEAR(f.y,e->y,r)) return 0;
    if (f.dx > 0 && e->x+back < f.x) return 0;
    if (f.dx < 0 && f.x+back < e->x) return 0;
    if (f.dy > 0 && e->y+back < f.y) return 0;
    if (f.dy < 0 && f.y+back < e->y) return 0;
    return 1;
}

static int8_t times4(int8_t n) {
    n += n;
    return n+n;
}

static void swing(void) {
    f.buffera = f.hits = f.crit = 0;
    if (++f.combo == 4) {
        f.combo = 0;
        if (HAS(R_MICA)) ignite();
    }
    if (f.weapon == 0) {
        f.attack = 6;
        f.lock = 17;
        CUE(FX_HOOK);
    } else if (f.weapon == 1) {
        f.attack = 4;
        f.lock = 26;
        f.needle.x = f.x;
        f.needle.y = f.y;
        f.needle.life = 48;
        f.needle.dx = times4(f.dx);
        f.needle.dy = times4(f.dy);
        f.returning = 0;
        CUE(FX_NEEDLE);
    } else {
        f.attack = 4;
        f.lock = 10;
        CUE(FX_CLAW);
    }
    if (HAS(R_SILK)) f.lock -= f.lock >> 2;
}

static void needle(void) {
    Shot *s = &f.needle;
    if (!s->life || !--s->life) return;
    if (!f.returning) {
        uint8_t x = s->x + s->dx;
        uint8_t y = s->y + s->dy;
        if (x < 10 || x > 150 || y < 34 || y > 134 || s->life <= 32 || blocked(x,y,8)) {
            f.returning = 1;
            f.hits = 0;
        } else {
            s->x = x;
            s->y = y;
        }
    }
    if (f.returning) {
        s->dx = dir(s->x,f.x);
        s->dy = dir(s->y,f.y);
        s->x += times4(s->dx) + s->dx + (HAS(R_SILK) ? s->dx+s->dx : 0);
        s->y += times4(s->dy) + s->dy + (HAS(R_SILK) ? s->dy+s->dy : 0);
        if (NEAR(s->x,f.x,4) && NEAR(s->y,f.y,4)) s->life = 0;
    }
}

static void control(uint8_t held) {
    int8_t dx = 0,dy = 0;
    if (held & J_LEFT) dx = -1;
    if (held & J_RIGHT) dx = 1;
    if (held & J_UP) dy = -1;
    if (held & J_DOWN) dy = 1;
    if (!f.dash && (dx || dy) && (!f.attack || f.bufferb)) {
        f.dx = dx;
        f.dy = dy;
    }
    if (f.bufferb && !f.cd) {
        f.brushed = f.bufferb = f.attack = 0;
        /* A longer crossing has a shorter grace period on landing. */
        if (OATH == GHOST) {
            f.dash = 9;
            f.cd = HAS(R_GALE) ? 17 : 27;
            if (f.inv < 11) f.inv = 11;
        } else {
            f.dash = 7;
            f.cd = HAS(R_GALE) ? 22 : 36;
            if (f.inv < 14) f.inv = 14;
        }
        f.sfx = FX_DASH;
    }
    if (f.dash) {
        dx = times4(f.dx);
        dy = times4(f.dy);
        if (dx && dy) {
            dx -= f.dx;
            dy -= f.dy;
        }
        walk(dx,dy);
    } else {
        if (!dx || !dy || (f.clock & 3u)) walk(dx,dy);
        if (((held & J_A) || f.buffera) && !f.lock && !f.needle.life) {
            /* Neutral attack turns back to the foe just crossed. */
            if (f.heat && f.brushed && !dx && !dy) {
                uint8_t i;
                for (i=0;i<3;i++) {
                    Foe *e = f.e+i;
                    if (!e->type || !(f.brushed & (1u<<i))) continue;
                    f.dx = dir(f.x,e->x);
                    f.dy = dir(f.y,e->y);
                    if (!f.dx && !f.dy) f.dy = -1;
                    break;
                }
            }
            swing();
        }
    }
    needle();
    DEC(f.buffera);
    DEC(f.bufferb);
}

/* Bresenham drift. The arena bounds mean major + minor fits in a byte. */
static void aim(Foe *e) {
    uint8_t a = dist(f.x,e->x), b = dist(f.y,e->y);
    e->dx = dir(e->x,f.x);
    e->dy = dir(e->y,f.y);
    if (a < b) {
        e->line.vertical = 1;
        e->line.major = b;
        e->line.minor = a;
    } else {
        if (!a) { a = 1; e->dx = 1; }
        e->line.vertical = 0;
        e->line.major = a;
        e->line.minor = b;
    }
    e->line.error = e->line.major >> 1;
}

static uint8_t drift(Line *l,uint8_t speed) {
    uint8_t n = 0;
    while (speed--) {
        l->error += l->minor;
        if (l->error >= l->major) {
            l->error -= l->major;
            ++n;
        }
    }
    return n;
}

static void lunge(Foe *e,uint8_t speed) {
    uint8_t n = drift(&e->line,speed);
    int8_t x = e->line.vertical ? n : speed;
    int8_t y = e->line.vertical ? speed : n;
    stride(e,e->dx < 0 ? -x : x,e->dy < 0 ? -y : y);
}

/* A zero velocity requests a precisely aimed shot. Patterns use integer
   velocities instead and share the same bounded four-object pool. */
static void fire(Foe *e,int8_t dx,int8_t dy) {
    Shot *s;
    for (s = f.shot; s != f.shot + (BOSS(e) ? 4 : 2); ++s) {
        if (s->life) continue;
        s->x = e->x;
        s->y = e->y;
        s->life = 76;
        s->bounce = e->type == 5;
        if (!dx && !dy) {
            s->dx = e->dx;
            s->dy = e->dy;
            s->line = e->line;
        } else {
            s->dx = dx;
            s->dy = dy;
            s->line.major = 0;
        }
        break;
    }
}

static void cross(Foe *e,uint8_t diag) {
    if (diag) {
        fire(e, 2, 2);
        fire(e,-2, 2);
        fire(e, 2,-2);
        fire(e,-2,-2);
    } else {
        fire(e, 2, 0);
        fire(e,-2, 0);
        fire(e, 0, 2);
        fire(e, 0,-2);
    }
}

static void volley(void) {
    Shot *s;
    for (s = f.shot; s != f.shot+4; ++s) {
        if (!f.alive) s->life = 0;
        if (!s->life) continue;
        --s->life;
        if (s->line.major) {
            uint8_t speed = HARD ? 3 : 2;
            uint8_t n = drift(&s->line,speed);
            int8_t x = s->line.vertical ? n : speed;
            int8_t y = s->line.vertical ? speed : n;
            s->x += s->dx < 0 ? -x : x;
            s->y += s->dy < 0 ? -y : y;
        } else {
            s->x += s->dx;
            s->y += s->dy;
        }
        if (s->x < 8 || s->x > 152 || s->y < 32 || s->y > 136) {
            if (s->bounce) {
                if (s->x < 8 || s->x > 152) s->dx = -s->dx;
                if (s->y < 32 || s->y > 136) s->dy = -s->dy;
                s->bounce = 0;
            } else s->life = 0;
        } else if (blocked(s->x,s->y,9)) s->life = 0;
        else if (NEAR(s->x,f.x,8) && NEAR(s->y,f.y,8)) {
            if (f.dash) ignite();
            else hurt(1);
            s->life = 0;
        }
    }
}

/*                              beetle candle flea knight wisp assassin | bosses */
static const uint8_t tell[]   = {0, 24, 24, 17, 29, 20, 14, 29, 25, 22};
static const uint8_t rush[]   = {0, 17,  0, 14,  6,  0, 11, 23, 21, 16};
static const uint8_t rest[]   = {0, 32, 22, 19, 36, 21, 12, 35, 21, 20};
static const uint8_t pursue[] = {0, 33, 39, 21, 26, 30, 22, 29, 28, 22};

static void prepare(Foe *e) {
    aim(e);
    e->state = AIM;
    e->pose = 1;
    e->timer = tell[e->type];
    if (HARD) e->timer -= 3;
    if (e->phase) e->timer -= 5;
    if (!f.sfx || (f.sfx>=FX_HOOK && f.sfx<=FX_CLAW)) f.sfx = FX_WARN;
}

static void recover(Foe *e) {
    e->state = REST;
    e->pose = 2;
    e->timer = rest[e->type];
    if (e->phase || HARD) e->timer -= 5;
    ++e->cycle;
}

/* A pursuer that runs into a pillar walks along its nearest edge. The
   center of an obstacle gets a consistent tie break to prevent oscillation. */
static void sidestep(Foe *e) {
    Wall *w;
    for (w=f.wall; w!=f.wall+3; ++w) {
        if (w->type!=1 || !NEAR(e->x,w->x,14) || !NEAR(e->y,w->y,14)) continue;
        if (dist(e->x,w->x) == 14) stride(e,0,e->y<w->y ? -1 : 1);
        else stride(e,e->x<w->x ? -1 : 1,0);
        return;
    }
}

static void pursue_target(Foe *e) {
    uint8_t distance;
    aim(e);
    distance = e->line.major;
    if (e->timer == 0 && (e->type != 4 || distance < 28)) {
        prepare(e);
        return;
    }
    if (e->type == 2 || e->type == 5) {
        if (distance < 36 && (f.clock&1u)) stride(e,-e->dx,-e->dy);
        else if (e->type == 5 || !(f.clock&3u)) {
            if (e->cycle&1u) stride(e,-e->dy,e->dx);
            else stride(e,e->dy,-e->dx);
        }
    } else if (distance > 9 && ((f.clock&1u) || e->type == 6 || HARD || e->phase)) {
        /* Keep opening space to dodge a telegraph at point blank. */
        uint8_t x = e->x, y = e->y;
        if (e->line.vertical) {
            stride(e,0,e->dy);
            if (e->y == y) sidestep(e);
            else if (e->dx) stride(e,e->dx,0);
        } else {
            stride(e,e->dx,0);
            if (e->x == x) sidestep(e);
            else if (e->dy) stride(e,0,e->dy);
        }
    }
}

static void begin_rush(Foe *e) {
    uint8_t t = e->type;
    if (e->nova) {
        e->nova = 0;
        cross(e,e->cycle&1u);
        recover(e);
        /* The Watch's first charge after its nova is always a double. */
        if (t == 9) e->cycle = 0;
        return;
    }
    if (t == 2 || t == 5) {
        fire(e,0,0);
        recover(e);
        return;
    }
    e->state = RUSH;
    e->timer = rush[t];
    if (t == 9) cross(e,e->cycle&1u);
}

static void rush_target(Foe *e) {
    uint8_t t = e->type;
    if (t == 3 || t == 8) {
        /* Stop at the original target instead of overshooting on short hops. */
        uint8_t n = rush[t] - e->timer;
        uint8_t speed = t == 3 ? 3 : 4;
        if (e->line.major > (n-1)*speed) lunge(e,speed);
        e->lift = n < e->timer ? n : e->timer;
        if (e->timer) return;
        n = t == 3 ? 15 : 24;
        if (NEAR(f.x,e->x,n) && NEAR(f.y,e->y,n)) hurt(t == 3 ? 1 : 2);
        if (!e->type) return; /* A thorns counter can kill the attacker. */
        if (t == 8) {
            f.shake = 5;
            aim(e);
            fire(e,0,0);
            if (e->phase) cross(e,e->cycle&1u);
        }
    } else if (t == 4) {
        if (e->line.major > 2*(rush[t]-e->timer)+4) lunge(e,2);
        if (e->timer) return;
        if (NEAR(e->x,f.x,22) && NEAR(e->y,f.y,22) &&
            (e->line.vertical ? dir(e->y,f.y)!=-e->dy : dir(e->x,f.x)!=-e->dx)) hurt(2);
    } else {
        uint8_t r = BOSS(e) ? 18 : 11;
        lunge(e, t == 6 || t == 9 || e->phase ? 4 : 3);
        if (NEAR(e->x,f.x,r) && NEAR(e->y,f.y,r)) hurt((ELITE || BOSS(e)) ? 2 : 1);
        if (!e->type || e->timer) return;
        if (t == 7) {
            cross(e,e->phase && (e->cycle&1u));
            f.shake = 5;
        }
    }
    /* Rapid double cut. Each second cut retargets and gets a fresh tell. */
    if ((t == 6 || (t == 9 && e->phase)) && !(e->cycle&1u)) {
        ++e->cycle;
        prepare(e);
    } else recover(e);
}

static void think(Foe *e) {
    if (e->burn && !(--e->burn & 15u)) {
        wound(e,1);
        if (!e->type) return;
    }
    if (BOSS(e) && !e->phase && e->hp <= (e->maxhp>>1)) {
        e->phase = 1;
        if (e->type >= 8) {
            /* Clear the old formation before telegraphing a four-shot nova. */
            uint8_t i;
            for (i=0;i<4;i++) f.shot[i].life = 0;
            prepare(e);
            e->lift = 0;
            e->nova = 1;
            e->timer = 24;
        }
        f.sfx = FX_BOSS;
        f.shake = 6;
    }
    if (e->stun) {
        --e->stun;
        return;
    }
    if (e->timer) --e->timer;
    switch (e->state) {
    case PURSUIT:
        pursue_target(e);
        break;
    case AIM:
        if (!e->timer) begin_rush(e);
        break;
    case RUSH:
        rush_target(e);
        break;
    default:
        if (e->type == 8 && (e->timer == 16 || (e->phase && e->timer == 7))) {
            aim(e);
            fire(e,0,0);
        }
        if (!e->timer) {
            e->state = PURSUIT;
            e->timer = pursue[e->type];
            if (HARD || e->phase) e->timer >>= 1;
            e->pose = 0;
        }
    }
}

static const uint8_t health[] = {0,13,10,13,19,17,19,64,156,214};
void fight_start(uint16_t seed,uint8_t difficulty) BANKED {
    uint8_t i;
    f.x = 80;
    f.y = 116;
    f.dx = 0;
    f.dy = -1;
    f.alive = f.needle.life = f.clock = f.lock = f.hits = f.combo = 0;
    f.dash = f.cd = f.inv = f.attack = f.crit = f.freeze = f.shake = 0;
    f.sfx = f.brushed = f.buffera = f.bufferb = f.returning = 0;
    f.heat = HAS(R_OIL) ? 1 : 0;
    f.shield = HAS(R_PEARL) ? 1 : 0;
    f.drains = 2;
    f.difficulty = difficulty;
    for (i=0;i<4;i++) f.shot[i].life = 0;
    for (i=0;i<3;i++) {
        Foe *e = f.e+i;
        if (!e->type) continue;
        ++f.alive;
        e->hp = health[e->type];
        if (!BOSS(e)) {
            /* Later regions account for stronger seal combinations. */
            if (difficulty & 8u) e->hp = (e->hp << 1) + (e->hp >> 1);
            else if (difficulty & 4u) e->hp += e->hp >> 1;
            if (ELITE) e->hp += e->hp >> 2;
        }
        if (HARD) e->hp += e->type == 9 ? 36 : (e->hp >> 2) + (e->hp >> 3);
        e->maxhp = e->hp;
        e->nova = e->lift = e->flash = e->phase = e->pose = e->cycle = e->burn = e->stun = 0;
        e->state = PURSUIT;
        e->timer = 18 + (i<<4) + (seed & 15u);
        seed >>= 4;
        aim(e);
    }
}

void fight_tick(uint8_t held,uint8_t pressed) BANKED {
    Foe *e;
    uint8_t mask = 1;
    f.sfx = 0;
    if (pressed & J_A) f.buffera = OATH == GHOST ? 11 : 9;
    if (pressed & J_B) f.bufferb = 6;
    if (f.freeze) {
        --f.freeze;
        return;
    }
    ++f.clock;
    DEC(f.shake);
    DEC(f.cd);
    DEC(f.lock);
    DEC(f.attack);
    DEC(f.dash);
    DEC(f.inv);
    control(held);
    for (e = f.e; e != f.e+3; ++e,mask <<= 1) {
        uint8_t r;
        if (!e->type) continue;
        DEC(e->flash);
        r = BOSS(e) ? 19 : 12;
        if (f.dash && NEAR(f.x,e->x,r) && NEAR(f.y,e->y,r)) {
            ignite();
            if (!(f.brushed & mask) && HAS(R_SPUR)) wound(e,2);
            f.brushed |= mask;
        }
        if (!e->type) continue;
        if (!(f.hits & mask)) {
            uint8_t strike = 0;
            if (f.needle.life) {
                r -= 2;
                strike = NEAR(f.needle.x,e->x,r) && NEAR(f.needle.y,e->y,r);
            } else if (f.weapon != 1 && f.attack) strike = in_arc(e);
            if (strike) {
                f.hits |= mask;
                hit(e);
            }
        }
        if (e->type) think(e);
    }
    volley();
    if (f.alive && !f.inv) {
        Wall *w;
        for (w=f.wall; w!=f.wall+3; ++w) {
            if (w->type == 2 && NEAR(w->x,f.x,9) && NEAR(w->y,f.y,9)) hurt(1);
        }
    }
}

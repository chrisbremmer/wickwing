/* Host-side contracts against the exact combat module. No renderer or GBDK.
   The bot benchmark runs real room, loot and combat logic with a simplified economy. */
#include "play.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RELIC(id) ((uint16_t)(1u << (id)))
#define TICK(k) fight_tick((k),0)

Run run;
Profile profile;
u8 wave;
u8 state, cursor, region, variant, cleared, left, right, crack, boss, hold, tap, age, door, offers[3], cost, last, page, flash;
u16 tick, steps;
static uint32_t random_state;

static uint16_t roll(void) {
    random_state = 1664525u * random_state + 1013904223u;
    return random_state >> 16;
}

static void add(int index,int type,int x,int y) {
    Foe *e = &f.e[index];
    e->type = type;
    e->x = x;
    e->y = y;
}

static void setup(int type,int weapon,uint16_t relics) {
    memset(&f,0,sizeof f);
    f.hp = f.maxhp = 8;
    f.weapon = weapon;
    f.relics = relics;
    add(0,type,80,96);
    fight_start(1,0);
}

static void ticks(unsigned n,uint8_t held) {
    while (n--) TICK(held);
}

static void movement(void) {
    setup(0,0,0);
    ticks(180,J_RIGHT);
    assert(f.x==146 && f.y==116);
    ticks(180,J_UP|J_LEFT);
    assert(f.x==14 && f.y==38);
    ticks(180,J_DOWN);
    assert(f.y==130);
    setup(0,0,0);
    f.wall[0] = (Wall){80,88,1};
    ticks(50,J_UP);
    assert(f.y==102);
    fight_tick(J_UP|J_B,J_B);
    assert(f.cd && f.inv && f.dash);
    ticks(20,J_UP);
    assert(f.y==102 && !f.dash);
    ticks(80,J_RIGHT|J_UP);
    assert(f.x>110 && f.y<90);
    setup(1,0,0);
    f.wall[0] = (Wall){80,116,2};
    TICK(0);
    assert(f.hp==7 && f.inv && f.freeze);
    fight_tick(J_B,J_B);
    ticks(4,0);
    assert(f.dash && f.hp==7);
    setup(1,0,0);
    f.wall[2] = (Wall){80,100,2};
    fight_tick(J_UP|J_B,J_B);
    ticks(9,0);
    assert(f.hp==8 && f.heat && f.y==88);
    TICK(J_A);
    assert(f.crit && !f.heat && f.e[0].hp==f.e[0].maxhp-9);
    setup(1,0,0);
    fight_tick(J_UP|J_A|J_B,J_A|J_B);
    ticks(7,0);
    assert(f.dy==1 && f.crit && f.e[0].hp==f.e[0].maxhp-9);
}

static void relics(void) {
    Foe *e = &f.e[0];
    setup(9,0,0);
    TICK(J_A);
    assert(e->hp==e->maxhp-3 && f.attack && f.freeze);
    ticks(16,J_A);
    assert(e->hp==e->maxhp-3);
    ticks(5,J_A);
    assert(e->hp==e->maxhp-6);
    setup(9,0,RELIC(R_FLINT)|RELIC(R_GLASS));
    TICK(J_A);
    assert(e->hp==e->maxhp-7);
    f.wall[1]=(Wall){80,116,2};
    ticks(3,0);
    assert(f.hp==6);
    setup(9,0,RELIC(R_OIL)|RELIC(R_SUN)|RELIC(R_FANG)|RELIC(R_RIME)|RELIC(R_ASH));
    f.hp=4;
    TICK(J_DOWN|J_A);
    assert(f.heat && f.hp==4); /* A miss preserves the stored flame. */
    ticks(17,J_UP);
    TICK(J_A);
    assert(e->hp==e->maxhp-15 && !f.heat && f.crit && e->stun && e->burn && f.hp==5 && f.drains==1);
    ticks(74,0);
    assert(e->hp==e->maxhp-19 && !e->burn);
    setup(9,0,RELIC(R_ASH)|RELIC(R_RIME)|RELIC(R_OIL));
    e->burn=42;
    TICK(J_A);
    assert(e->hp==e->maxhp-12 && e->burn>60);
    setup(9,0,RELIC(R_OIL)|RELIC(R_CHOIR)|RELIC(R_ASH));
    add(1,3,40,48);
    fight_start(2,0);
    TICK(J_A);
    assert(f.e[1].hp==f.e[1].maxhp-4 && f.e[1].burn>60);
    setup(1,0,RELIC(R_CROWN)|RELIC(R_OIL)|RELIC(R_SUN));
    TICK(J_A);
    assert(!f.alive && f.heat);
    setup(9,0,RELIC(R_PEARL)|RELIC(R_THORN));
    f.wall[1] = (Wall){80,116,2};
    f.shot[0].x=80;
    f.shot[0].y=64;
    f.shot[0].life=50;
    TICK(0);
    assert(e->hp==e->maxhp-5 && f.hp==8 && !f.shield && !f.shot[0].life);
    setup(9,0,RELIC(R_GALE)|RELIC(R_SPUR));
    fight_tick(J_UP|J_B,J_B);
    assert(f.cd==22);
    ticks(8,0);
    assert(f.heat && e->hp==e->maxhp-2);
    setup(0,0,RELIC(R_MICA)|RELIC(R_SILK));
    TICK(J_A);
    assert(f.lock==13);
    ticks(42,J_A);
    assert(f.combo==0 && f.heat);
    setup(7,1,0);
    TICK(J_A);
    assert(f.needle.life);
    ticks(35,0);
    assert(!f.needle.life && e->hp==e->maxhp-4);
    setup(7,2,0);
    TICK(J_A);
    ticks(22,J_A);
    assert(e->hp==e->maxhp-6);
}

static void oaths(void) {
    Foe *e=&f.e[0];
    setup(1,0,RELIC(R_OIL)|RELIC(R_ASH));
    add(1,2,32,48);
    fight_start(1,0x10);
    TICK(J_A);
    assert(e->hp==e->maxhp-11 && e->burn);
    assert(f.e[1].hp==f.e[1].maxhp-2 && !f.e[1].burn);
    f.relics |= RELIC(R_CHOIR);
    fight_start(1,0x10);
    TICK(J_A);
    assert(e->hp==e->maxhp-11 && f.e[1].hp==f.e[1].maxhp-6 && f.e[1].burn);
    setup(7,0,0);
    fight_start(1,0x20);
    TICK(J_A);
    assert(e->hp==e->maxhp-2);
    fight_start(1,0x20);
    fight_tick(J_UP|J_A|J_B,J_A|J_B);
    assert(f.dash==9 && f.cd==27 && f.inv==11);
    ticks(9,0);
    assert(f.y==80 && !f.dash && f.crit && e->hp==e->maxhp-9);
    f.relics=RELIC(R_GALE);
    fight_start(1,0x20);
    fight_tick(J_B,J_B);
    assert(f.cd==17);
    setup(7,0,0);
    fight_start(1,0x30);
    f.hp=5;
    TICK(J_A);
    assert(e->hp==e->maxhp-3);
    fight_start(1,0x30);
    f.wall[0]=(Wall){80,116,2};
    f.shield=1;
    TICK(0);
    assert(!f.heat && !f.shield && f.hp==5);
    f.inv=f.freeze=0;
    TICK(0);
    assert(f.hp==4 && f.heat);
    ticks(4,J_A);
    assert(f.crit && e->hp==e->maxhp-12);
    fight_start(1,0x30);
    TICK(J_A);
    assert(e->hp==e->maxhp-6);
}

static void consistency(void) {
    int enemies = 0, shots = 0, boss = 0;
    assert(f.x>=14 && f.x<=146 && f.y>=38 && f.y<=130);
    assert(f.hp<=f.maxhp && f.heat<=1 && f.alive<=3);
    for (int i=0;i<3;i++) {
        Foe *e = &f.e[i];
        if (!e->type) continue;
        ++enemies;
        if (e->type>=7) boss=1;
        assert(e->hp && e->hp<=e->maxhp && e->pose<=2 && e->phase<=1);
        assert(e->x>=14 && e->x<=146 && e->y>=38 && e->y<=130);
    }
    for (int i=0;i<4;i++) shots+=!!f.shot[i].life;
    assert(enemies==f.alive && shots<=(boss?4:2));
}

static void enemies(void) {
    setup(4,0,0);
    TICK(J_A);
    assert(f.e[0].hp==f.e[0].maxhp-1); /* Shield faces down. */
    setup(4,0,0);
    f.y=76;
    TICK(J_DOWN|J_A);
    assert(f.e[0].hp==f.e[0].maxhp-3); /* Strike from behind. */
    setup(9,0,0);
    f.e[0].hp=f.e[0].maxhp/2;
    for (int i=0;i<4;i++) {
        f.shot[i].life=48;
        f.shot[i].x=32;
        f.shot[i].y=64;
    }
    TICK(0);
    assert(f.e[0].nova && f.e[0].pose==1 && !f.shot[0].life);
    ticks(22,0);
    assert(!f.shot[0].life);
    TICK(0);
    assert(!f.e[0].nova && f.shot[3].life);
    assert(f.e[0].cycle==0);
    int chained=0;
    for (int i=0;i<90;i++) {
        TICK(0);
        if (f.e[0].cycle==1 && f.e[0].pose==1) chained=1;
    }
    assert(chained);
    for (unsigned t=1;t<=9;t++) {
        int warned = 0, recovered = 0, damaged = 0;
        setup(t,0,0);
        if (t>=7) {
            f.e[0].hp /= 2;
            TICK(0);
            assert(f.e[0].phase);
        }
        for (int i=0;i<400;i++) {
            TICK(0);
            consistency();
            warned |= (f.e[0].pose==1);
            recovered |= (f.e[0].pose==2);
            damaged |= (f.hp<8);
            assert(!damaged || warned);
            if (!f.hp) break;
        }
        if (!warned || !recovered || !damaged)
            fprintf(stderr,"Enemy %u warned %d recovered %d damaged %d\n",t,warned,recovered,damaged);
        assert(warned && recovered && damaged);
    }
    setup(4,0,0);
    f.e[0].y=48;
    f.wall[0]=(Wall){80,80,1};
    ticks(300,0);
    assert(f.hp<8); /* Walk around a centered pillar without oscillating. */
    setup(2,0,0);
    while (!f.shot[0].life && f.clock<120) TICK(0);
    assert(f.shot[0].life);
    f.x = f.shot[0].x;
    f.y = f.shot[0].y;
    fight_tick(J_DOWN|J_B,J_B);
    assert(f.heat && f.hp==8 && !f.shot[0].life);
}

static void replay(void) {
    Fight trace[192];
    for (int pass=0;pass<2;pass++) {
        random_state=0x6f29u;
        memset(&run,0,sizeof run);
        memset(&f,0,sizeof f);
        run.seed=0x6195;
        run.hp=run.maxhp=10;
        run.weapon=1;
        run.depth=11;
        run.route=HUNT;
        run.relics=RELIC(R_FLINT)|RELIC(R_SPUR)|RELIC(R_RIME);
        layout();
        for (int frame=0;frame<192;frame++) {
            uint8_t input=roll()&63u;
            fight_tick(input,input&(J_A|J_B));
            if (!pass) trace[frame]=f;
            else assert(!memcmp(&trace[frame],&f,sizeof f));
        }
    }
}

static void exercise(void) {
    for (unsigned seed=1;seed<=256;seed++) {
        random_state = seed;
        setup(1,seed%3,roll());
        if (seed&1) add(0,7+seed%3,80,64);
        else for (int i=0;i<3;i++) add(i,1+roll()%6,32+i*48,48+i*16);
        f.wall[0] = (Wall){56,80,1};
        f.wall[1] = (Wall){104,80,2};
        f.wall[2] = (Wall){96,104,1};
        fight_start(roll(),seed&3u);
        for (int i=0;i<600 && f.alive && f.hp;i++) {
            uint8_t input = roll()&63;
            fight_tick(input,input & (J_A|J_B));
            consistency();
        }
    }
}

/* The hero can move orthogonally along this four pixel grid. A flood-fill
   on these cells certifies actual clearances and rejects burning paths. */
enum { W=33, H=23, CELLS=W*H };
static int queue[CELLS], seen[CELLS];
static uint8_t grid[CELLS];
static const int adjacent[4]={1,-1,W,-W};

static int cell(int x,int y) {
    /* Halfway between grid points along a boundary, round into the arena. */
    int col=(x-14)/4, row=(y-38)/4;
    if (col>=W) col=W-1;
    if (row>=H) row=H-1;
    assert(col>=0 && row>=0);
    return row*W+col;
}
static int px(int c) { return 16+4*(c%W); }
static int py(int c) { return 40+4*(c/W); }

static int free_at(int x,int y) {
    for (int i=0;i<3;i++) {
        Wall *w = &f.wall[i];
        int clearance = w->type==1 ? 13 : 9;
        if (w->type && abs(x-w->x)<=clearance && abs(y-w->y)<=clearance)
            return 0;
    }
    return 1;
}

static void build_grid(void) {
    for (int c=0;c<CELLS;c++) grid[c]=free_at(px(c),py(c));
}

static void flood(int start) {
    int n=1;
    memset(seen,0,sizeof seen);
    seen[start]=1;
    queue[0]=start;
    for (int i=0;i<n;i++) {
        int c=queue[i];
        for (int j=0;j<4;j++) {
            int k=c+adjacent[j];
            if (k<0 || k>=CELLS || (j<2 && c/W!=k/W) || seen[k] || !grid[k]) continue;
            seen[k]=seen[c]+1;
            queue[n++]=k;
        }
    }
}

static void routes(void) {
    static Wall layouts[128][3];
    unsigned count=0,rooms=0;
    run.hp=run.maxhp=8;
    run.relics=RELIC(R_FANG)|RELIC(R_OIL)|RELIC(R_PEARL);
    for (unsigned seed=1;seed<65536;seed++) {
        run.seed=seed;
        unsigned branches=1;
        int cracks=0;
        for (run.depth=0;run.depth<15;run.depth++) {
            unsigned next=0,any_crack=0;
            for (run.route=0;run.route<=CRYPT;run.route++) {
                if (!(branches&(1u<<run.route))) continue;
                layout();
                ++rooms;
                assert(region==run.depth/5 && boss==(run.depth%5==4));
                assert(f.alive>=1 && f.alive<=3);
                assert(!boss || (f.alive==1 && f.e[0].type==7+region));
                assert(left<=CRYPT && right<=CRYPT);
                if ((run.depth%5)==3) assert(left==GUARDIAN && right==GUARDIAN);
                next |= (1u<<left)|(1u<<right);
                any_crack |= crack;
                assert(free_at(f.x,f.y));
                for (int i=0;i<3;i++) {
                    Foe *e=&f.e[i];
                    if (!e->type) continue;
                    assert(e->type<=9 && free_at(e->x,e->y));
                    for (int j=0;j<i;j++) {
                        Foe *other=&f.e[j];
                        assert(abs(other->x-e->x)>=16 || abs(other->y-e->y)>=16);
                    }
                }
                if (wave) {
                    assert(!boss && f.shield && f.heat && f.drains==2);
                    for (int i=0;i<3;i++) f.e[i].type=0;
                    f.alive=0;
                    f.shield=f.heat=0;
                    f.drains=1;
                    f.cd=12;
                    f.inv=6;
                    f.y=(seed&1)?84:85;
                    reinforce();
                    assert(!wave && f.alive==2 && f.drains==1 && !f.heat && !f.shield);
                    assert(f.cd==12 && f.inv==6);
                    for (int i=0;i<2;i++) {
                        Foe *e=&f.e[i];
                        assert(e->type && e->type<=6 && free_at(e->x,e->y));
                        assert(abs(e->y-f.y)>=40);
                    }
                    f.y=116;
                }
                unsigned existing=0;
                while (existing<count && memcmp(f.wall,layouts[existing],sizeof f.wall))
                    ++existing;
                if (existing<count) continue;
                assert(count<128);
                memcpy(layouts[count++],f.wall,sizeof f.wall);
                build_grid();
                flood(cell(f.x,f.y));
                for (int x=40;x<=120;x+=40) assert(seen[cell(x,40)]);
                assert(seen[cell(32,48)] && seen[cell(128,48)] && seen[cell(80,48)]);
            }
            cracks+=!!any_crack;
            branches=next;
        }
        assert(cracks==3 && branches);
    }
    printf("%u route states, %u wall records across every nonzero 16-bit start seed.\n",rooms,count);
}

static void loot(void) {
    for (unsigned mask=0;mask<65536;mask++) {
        run.relics=mask;
        run.rng=(uint16_t)(mask|1);
        run.route=mask%4;
        boss=mask%5==0;
        region=mask%3;
        state=PLAY;
        run.hp=6;
        run.maxhp=8;
        draw_loot();
        assert(offers[2]==16 && (offers[0]!=offers[1] || offers[1]==16));
        for (int i=0;i<2;i++) {
            assert(offers[i]<=16 && !(mask&(1u<<offers[i])));
        }
        award(0);
        if (offers[0]==R_HONEY) assert(run.maxhp==10 && run.hp==8);
        if (offers[0]==16) assert(run.hp==8);
        else {
            assert(run.relics==(mask|RELIC(offers[0])));
            assert(profile.seen&RELIC(offers[0]));
        }
    }
}

/* A simple reaction-limited bot. It cannot see AI timers or enemy shots.
   It holds attack, closes the gap and steers around visible obstacles. */
static uint8_t decide(unsigned style) {
    int range=255,dx=0,dy=0,windup=0;
    for (int i=0;i<3;i++) {
        Foe *e=&f.e[i];
        if (!e->type) continue;
        int x=(int)e->x-f.x, y=(int)e->y-f.y;
        int r=abs(x)>abs(y) ? abs(x):abs(y);
        if (r>=range) continue;
        range=r;
        dx=x;
        dy=y;
        windup=e->pose==1;
    }
    uint8_t keys=J_A;
    if (style && !f.cd && (range<23 || (range<36 && windup))) keys|=J_B;
    int x=f.x,y=f.y;
    if (range>16) for (int i=0;i<range;i+=4) {
        if (abs(f.x+dx-x)>2) x+=dx<0?-4:4;
        if (abs(f.y+dy-y)>2) y+=dy<0?-4:4;
        if (free_at(x,y)) continue;
        int start=cell(f.x,f.y);
        if (!grid[start]) {
            int best=65536;
            for (int j=0;j<CELLS;j++) if (grid[j]) {
                int d=(abs(f.x-px(j))+abs(f.y-py(j)))*8+abs(f.x+dx-px(j))+abs(f.y+dy-py(j));
                if (d<best) { start=j; best=d; }
            }
        }
        flood(start);
        int best=65536,goal=start;
        for (int j=0;j<CELLS;j++) {
            if (!seen[j]) continue;
            int d=abs(f.x+dx-px(j))+abs(f.y+dy-py(j));
            if (d<best) {best=d; goal=j;}
        }
        while (seen[goal]>3) {
            for (int j=0;j<4;j++) {
                int k=goal+adjacent[j];
                if (k<0 || k>=CELLS || (j<2 && goal/W!=k/W) || seen[k]!=seen[goal]-1) continue;
                goal=k;
                break;
            }
        }
        if (seen[goal]>1) {
            dx=px(goal)-f.x;
            dy=py(goal)-f.y;
            if (abs(dx)<3 && abs(dy)>abs(dx)) dx=0;
            if (abs(dy)<3 && abs(dx)>abs(dy)) dy=0;
        }
        break;
    }
    if (dx) keys |= dx<0 ? J_LEFT:J_RIGHT;
    if (dy) keys |= dy<0 ? J_UP:J_DOWN;
    return keys;
}

static unsigned stalls;
static unsigned fixed_oath;
static unsigned campaign(unsigned seed,unsigned weapon,unsigned hard,unsigned style,unsigned starter,unsigned *frames) {
    memset(&run,0,sizeof run);
    memset(&f,0,sizeof f);
    /* Spread the sample over both bytes, preserving the cartridge's odd seeds. */
    run.seed=run.rng=(uint16_t)((seed*40503u<<1)|1u);
    run.hp=run.maxhp=8;
    run.weapon=weapon;
    run.hard=hard;
    random_state=seed;
    state=PLAY;
    if (starter<16) {
        offers[0]=starter;
        award(0);
    }
    for (run.depth=0;run.depth<15;run.depth++) {
        if (run.depth==5) run.visited=fixed_oath ? fixed_oath : 1+(seed%3);
        layout();
        assert(((f.difficulty >> 4)&3)==run.visited);
        build_grid();
        unsigned elapsed=0;
        uint8_t held=0;
        while (f.alive && f.hp && elapsed<2700) {
            uint8_t pressed=0;
            if (!(elapsed%8)) {
                uint8_t k=decide(style);
                pressed=k&~held;
                held=k;
            }
            fight_tick(held,pressed);
            if (!f.alive && wave && f.hp) {
                reinforce();
                assert(((f.difficulty >> 4)&3)==run.visited);
            }
            ++elapsed;
        }
        *frames+=elapsed;
        if (f.hp && f.alive) ++stalls;
        if (!f.hp || f.alive) return run.depth;
        run.hp=f.hp;
        run.cash+=run.route==HUNT?4:2;
        if (boss || run.route==SPRING) {
            run.hp+=boss?2:3;
            if (run.hp>run.maxhp) run.hp=run.maxhp;
        } else {
            draw_loot();
            unsigned choice=run.route==BAZAAR ? 0 : roll()%2;
            if (run.hp<4 || run.cash<cost) choice=2;
            if (choice!=2) run.cash-=cost;
            award(choice);
        }
        run.route=roll()%2 ? left:right;
    }
    return 15;
}

/* Counterfactual comparison. Grant a single extra seal before the first
   chamber. This can change subsequent offers, so it measures a head start
   rather than attributing every in-game win to an individual item. */
static void seal_sweep(void) {
    const char *names[]={"Flint","Honey","Gale","Ash","Choir","Pearl","Spur","Oil",
                         "Fang","Glass","Rime","Mica","Silk","Thorn","Sun","Crown"};
    puts("Bonus starting seal vs normal dash policy. Wins per 256 seeds.");
    puts("seal   hook needle claw");
    for (unsigned starter=0;starter<16;starter++) {
        printf("%-6s",names[starter]);
        for (unsigned weapon=0;weapon<3;weapon++) {
            unsigned wins=0, frames=0;
            for (unsigned s=1;s<=256;s++)
                wins+=campaign(s,weapon,0,1,starter,&frames)==15;
            printf(" %4u",wins);
        }
        puts("");
    }
}

/* Isolate oath effects with the same route bot and matched initial seeds. */
static void oath_sweep(void) {
    puts("Oath selection. Wins per 256 seeds, hook / needle / claw.");
    for (unsigned hard=0;hard<2;hard++) for (fixed_oath=1;fixed_oath<=3;fixed_oath++) {
        printf("%s %-5s",hard?"eclipse":"normal ",fixed_oath==1?"flame":fixed_oath==2?"ghost":"blood");
        for (unsigned weapon=0;weapon<3;weapon++) {
            unsigned wins=0,frames=0;
            for (unsigned seed=1;seed<=256;seed++)
                wins+=campaign(seed,weapon,hard,1,16,&frames)==15;
            printf(" %4u",wins);
        }
        puts("");
    }
    fixed_oath=0;
}

int main(int argc,char **argv) {
    movement();
    relics();
    oaths();
    enemies();
    exercise();
    replay();
    routes();
    loot();
    puts("Contracts passed. Room and loot simulation, 8-tick bot, 256 seeds per cell.");
    puts("mode policy weapon wins mean_rooms winning_seconds");
    for (unsigned hard=0;hard<2;hard++) for (unsigned style=0;style<2;style++)
        for (unsigned weapon=0;weapon<3;weapon++) {
            unsigned rooms=0,wins=0,winframes=0;
            for (unsigned s=1;s<=256;s++) {
                unsigned frames=0;
                unsigned r=campaign(s,weapon,hard,style,16,&frames);
                rooms+=r;
                if (r==15) { wins++; winframes+=frames; }
            }
            printf("%s %s %s %3u %5.2f %5.2f\n", hard?"eclipse":"normal",style?"dash":"walk",
                weapon==0?"hook":(weapon==1?"needle":"claw"),wins,rooms/256.,
                wins ? (double)winframes/(wins*59.73):0.0);
        }
    for (int i=1;i<argc;i++) {
        if (!strcmp(argv[i],"--seals")) seal_sweep();
        if (!strcmp(argv[i],"--oaths")) oath_sweep();
    }
    printf("Bot timeouts (45 s per arena): %u\n",stalls);
    return 0;
}

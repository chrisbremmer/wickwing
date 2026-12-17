#ifdef __SDCC
#pragma bank 13
#endif
#include "play.h"
static u16 random_state;
static u8 roll(void) {
    random_state^=random_state<<7;
    random_state^=random_state>>9;
    random_state^=random_state<<8;
    return (u8)random_state;
}
// Safe sockets above and below a band of columns, coals and glass.
static const u8 plans[][9]={
    {1,5,10,1,15,10,0,0,0},
    {1,10,10,2,4,11,2,16,11},
    {1,5,11,1,15,9,2,10,10},
    {2,5,10,2,15,10,0,0,0},
    {1,7,9,1,13,11,0,0,0},
    {1,4,9,1,16,9,1,10,11},
    {2,6,10,1,10,9,2,14,10},
    {2,10,10,1,16,11,0,0,0},
    {1,6,11,2,11,9,0,0,0},
    {2,4,10,2,16,10,2,10,10},
    {1,6,10,1,14,10,0,0,0},
    {1,10,10,0,0,0,0,0,0}
};
static u8 next_seal(u8 fav,u16 used){
    u8 id=roll()&15;
    if(fav)id=8+(id&7);
    else if(!region && id>7) id-=8;
    for(u8 i=0;i<16;i++){
        if(!(used&(1u<<id))) return id;
        id=(id+1)&15;
    }
    return 16;
}
void draw_loot(void) BANKED {
    random_state=run.rng;
    offers[0]=next_seal(run.route==HUNT || run.route==BAZAAR || boss || state==VAULT,run.relics);
    offers[1]=next_seal(0,run.relics | (offers[0]<16?1u<<offers[0]:0));
    offers[2]=16;
    cost=run.route==BAZAAR?4:0;
    run.rng=random_state;
}
void award(u8 slot) BANKED {
    u8 seal=offers[slot];
    if(seal<16) {
        run.relics|=1u<<seal;
        profile.seen|=1u<<seal;
        if(seal==R_HONEY){run.maxhp+=2;run.hp+=2;}
    }else {
        run.hp+=2;
        if(run.hp>run.maxhp) run.hp=run.maxhp;
    }
}
void layout(void) BANKED {
    region=run.depth/5;
    boss=run.depth%5==4;
    wave=(!boss && ((region && run.route==HUNT) || run.depth==7 || run.depth==11 || run.depth==13));
    random_state=run.seed^(run.depth*811u+run.route*307u);
    if(!random_state)random_state=1;
    variant=(run.depth+run.seed%3)%3;
    left=roll()&3;
    right=(left+1+(roll()%3))&3;
    if(!run.depth){left=RELIQUARY;right=HUNT;}
    if(run.depth%5==3)left=right=GUARDIAN;
    if(boss)left=right=RELIQUARY;
    crack=run.depth%5==(1+((run.seed>>(region*3))%3));
    const u8 *plan=plans[roll()%12];
    for(u8 i=0;i<3;i++){
        Wall *w=f.wall+i;
        w->type=boss || !run.depth?0:*plan;
        w->x=plan[1]<<3;w->y=plan[2]<<3;plan+=3;
        f.e[i].type=0;
    }
    u8 count=boss||!run.depth?1:run.route==HUNT||region==2?3:2;
    for(u8 i=0;i<count;i++){
        Foe *e=f.e+i;
        e->x=count==1?80:i==0?32:i==1?128:80;
        e->y=48;
        e->type=boss?7+region:!run.depth?1:1+roll()%(2+region*2);
    }
    if(count>=2 && f.e[0].type==f.e[1].type)f.e[1].type=1+(f.e[0].type%(2+region*2));
    f.hp=run.hp;f.maxhp=run.maxhp;f.weapon=run.weapon;f.relics=run.relics;
    fight_start(random_state,(run.visited<<4)+(region<<2)+(run.hard<<1)+(run.route==HUNT));
}

// Reinforcements come from the far side, out of contact range.
// A wave cannot refill the oil, shield or vampiric charges.
void reinforce(void) BANKED {
    u8 hp=f.hp, x=f.x, y=f.y, heat=f.heat, shield=f.shield, combo=f.combo;
    u8 drains=f.drains, cd=f.cd, inv=f.inv;
    wave=0;
    for(u8 i=0;i<2;i++){
        Foe *e=f.e+i;
        e->x=i?128:32;
        e->y=y<85?128:44;
        e->type=1+roll()%(region==1?4:6);
    }
    fight_start(random_state,f.difficulty);
    f.x=x;f.y=y;f.hp=hp;f.combo=combo;f.heat=heat;
    f.shield=shield;f.drains=drains;f.cd=cd;f.inv=inv;
}

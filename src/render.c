#pragma bank 11
#include "play.h"
#include <string.h>
#include "pictures.h"

static const char * const routes[]={"SEAL","HUNT","SHOP","WELL","BOSS","CRYPT"};
static const char * const names[]={"MOSS BELL","VESPER","THE WATCH"};
static u8 count, health, cd, light, b_hp;
static u8 alive_mask, gleam, spark_x, spark_y, second;
static void square(u8 x,u8 y,u8 t,u8 p){
    put(x,y,t,p); put(x+1,y,t+1,p);
    put(x,y+1,t+2,p); put(x+1,y+1,t+3,p);
}
static void life(void){
    health=f.hp;
    for(u8 i=0;i<f.maxhp;i+=2) put(i>>1,0,health>i+1?240:health>i?242:241,INK);
}
static void dash(void){
    cd=f.cd?(f.cd+7)>>3:0;
    light=f.heat;
    for(u8 i=0;i<5;i++) put(i,1,(i+cd<5)?244:245,GOLD);
    put(6,1,light?243:0,GOLD);
}
static void bossbar(void){
    b_hp=f.e[0].hp;
    u8 stepsize=(f.e[0].maxhp+8)/10;
    for(u8 i=0,j=0;i<10;i++,j+=stepsize) put(10+i,1,b_hp>j?244:245,INK);
}
static void labels(void){
    for(u8 i=20;i<40;i++) {bg[i]=0;attr[i]=7;}
    word(2,1,routes[left],GOLD);
    word(13,1,routes[right],GOLD);
    square(4,2,9,5);
    square(14,2,9,5);
    if(crack) {square(9,2,13,5); put(9,1,255,GOLD);}
}
void exits(void) BANKED {
    labels();
    set_bkg_tiles(0,1,20,3,bg+20);
    VBK_REG=1;set_bkg_tiles(0,1,20,3,attr+20);VBK_REG=0;
}
void room(void) BANKED {
    scene(region,variant);
    alive_mask=gleam=0;second=wave;
    for(u8 i=0;i<3;i++){
        Wall *w=f.wall+i;
        if(w->type) square((w->x>>3)-1,(w->y>>3)-1,w->type==1?1:5,w->type+2);
    }
    memset(bg,0,40);memset(attr,INK,40);
    life();
    put(10,0,246,GOLD);
    number(11,0,run.cash,2,GOLD);
    if(boss) {memset(bg+9,0,10);word(9,0,names[region],GOLD);}
    else word(14,0,region==0?"JADE":region==1?"KILN":"GLASS",INK);
    number(19,0,run.depth%5+1,1,GOLD);
    dash();
    if(boss){bossbar();}
    else if(!run.depth)word(8,1,"A HIT B DASH",INK);
    else word(9,1,run.weapon==1?"NEEDLE":run.weapon==2?"TALONS":"WICK HOOK",INK);
    if(wave) put(8,0,255,GOLD);
    if(cleared) labels();
    show();
}
static void emit(u8 x,u8 y,u8 tile,u8 p){
    volatile OAM_item_t *o=&shadow_OAM[count++];
    o->y=y; o->x=x; o->tile=tile; o->prop=p;
}
static void pair(u8 x,u8 y,u8 tile,u8 p){
    u8 flip=p&OAMF_XFLIP?2:0;
    emit(x,y+8,tile+flip,p);emit(x+8,y+8,tile+2-flip,p);
}
static void monster(Foe *e){
    u8 t=e->type-1,y=e->y-e->lift;
    u8 p=e->dx<0?32:0;
    if(e->type<7){
        p|=e->flash?7:e->stun?3:e->burn?1:e->type;
        pair(e->x,y-((e->pose==0 && (f.clock&16))?1:0),e->pose==2?80+(t<<2):16+(t<<3)+(e->pose==1?4:0),p);
    }else{
        t=(t-6)<<5;
        if(e->pose==1)t+=16;
        p|=8|(e->flash?7:region==0?3:region==1?1:5);
        for(u8 j=0;j<2;j++){
            for(u8 i=0;i<4;i++)
                emit(e->x-8+(i<<3),y,t+((p&32)?6-2*i:2*i),p);
            t+=8; y+=16;
        }
    }
}
static u8 oldcount;
static const u8 flame[][2]={FLAME_A,FLAME_B,FLAME_C,FLAME_B};
// If we are near the limit, test the additional sprite's vertical extent.
// Reject only an actual ten-object line, including at the row seam of a boss.
static int8_t delta[17];
static u8 fits(u8 y,u8 need){
    if(count+need<=(boss && f.alive?14:10))return 1;
    memset(delta,0,17);
    for(u8 i=0;i<count;i++){
        int8_t d=shadow_OAM[i].y-y;
        if(d<=-16 || d>=16)continue;
        if(d>0)++delta[(u8)d];
        else{
            ++need;
            if(d<0)--delta[16+d];
        }
    }
    if(need>10)return 0;
    for(u8 i=1;i<16;i++){
        need+=delta[i];
        if(need>10)return 0;
    }
    return 1;
}
static void torch(void){
    if(!(tick&7)){
        u8 t=(tick>>3)&3;
        set_bkg_tiles(1,2,1,2,flame[t]);
        set_bkg_tiles(12,2,1,2,flame[t]);
        set_bkg_tiles(7,2,1,2,flame[t^2]);
        set_bkg_tiles(18,2,1,2,flame[t^2]);
    }
}
void render(void) BANKED {
    count=0;
    u8 p=f.heat?7:(f.inv&4)?5:0;
    if(f.dx<0)p|=32;
    u8 pose=f.dash?12:f.attack?8:(hold&15 && f.clock&8)?4:0;
    pair(f.x,f.y,pose,p);
    for(u8 i=0;i<4;i++){
        Shot *s=f.shot+i;
        if(s->life) emit(s->x+4,s->y+8,72,1);
    }
    u8 mask=0;
    for(u8 i=0;i<3;i++){
        Foe *e=f.e+i;
        if(e->type){
            mask|=1u<<i;
            monster(e);
        }else if(alive_mask&(1u<<i)){
            spark_x=e->x;spark_y=e->y;gleam=12;
        }
    }
    alive_mask=mask;
    if(second && !wave){
        second=0;
        bg[8]=0;
        set_bkg_tiles(8,0,1,1,bg+8);
    }
    torch();
    if(f.needle.life && fits(f.needle.y+8,1))emit(f.needle.x+4,f.needle.y+8,f.needle.dx?74:112,0);
    if(f.attack && f.weapon!=1 && fits(f.y+f.dy*13+8,2)){
        u8 x=f.x+f.dx*13,y=f.y+f.dy*13;
        pair(x,y,(f.weapon==2?104:64)+(f.dx?0:4),(f.dx<0?32:0)|(f.dy<0?64:0)|(f.crit?7:0));
    }else if(f.heat && fits(f.y-3,1)) emit(f.x+4,f.y-3,78,7);
    if(f.dash && fits(f.y+8-f.dy*12,1))emit(f.x+4-f.dx*12,f.y+8-f.dy*12,76,0);
    // A pair of cinders separates as a creature's wick goes out.
    if(gleam){
        u8 n=13-gleam--;
        if(count<=8){
            emit(spark_x+4+n,spark_y+6-n,n<5?78:76,7);
            emit(spark_x+4-n,spark_y+8+(n>>1),76,32);
        }
    }
    for(u8 i=count;i<oldcount;i++)hide_sprite(i);
    oldcount=count;
    if(f.hp!=health){life();set_bkg_tiles(0,0,9,1,bg);}
    if(!cleared){
        if(boss){
            if(b_hp!=f.e[0].hp){bossbar();set_bkg_tiles(10,1,10,1,bg+30);}
        }
        if(cd!=((f.cd+7)>>3)||light!=f.heat){
            dash();set_bkg_tiles(0,1,7,1,bg+20);
        }
    }
}

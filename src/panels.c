#pragma bank 5
#include "play.h"
#include <string.h>
static const char * const names[]={"FLINT","HONEY","GALE","ASH","CHOIR","PEARL","SPUR","OIL","FANG","GLASS","RIME","MICA","SILK","THORN","SUN","CROWN","NECTAR"};
static const char * const desc[]={
    "+1 HIT DAMAGE","+2 HP AND HEAL","FASTER DASH","CRITS BURN","CRIT HITS ALL","BLOCK FIRST HIT","DASH DEALS TWO","START LIT",
    "HEAL ON 2 CRITS","+3 HIT +1 HURT","CRITS FREEZE","4TH SWING LIT","STRIKE FASTER","HURT HITS ALL","CRIT BONUS X2","KEEP HEAT ON KO","HEAL TWO HP"};
static const char * const arms[]={"WICK HOOK","NEEDLE","TALONS"};
static const char * const style[]={"WIDE SWEEP","RETURNS TO YOU","QUICK AND CLOSE"};

static void frame(void){
    scene(255,0);
    for(u8 i=1;i<19;i++){put(i,0,248,GOLD);put(i,17,248,GOLD);}
    for(u8 i=1;i<17;i++){put(0,i,249,GOLD);put(19,i,249,GOLD);}
    put(0,0,250,GOLD);put(19,0,251,GOLD);
    put(0,17,252,GOLD);put(19,17,253,GOLD);
    put(9,0,254,GOLD);put(10,0,254,GOLD);
}
static u8 tiles[52],pals[52];
static void portrait(u8 id){
    scene(3,1);
    u16 src=220+(id<<2);
    u8 w=4,h=3;
    if(id==5){src=280;w=3;h=2;}
    for(u8 i=0;i<h;i++){
        memcpy(tiles+i*w,bg+src,w);
        memcpy(pals+i*w,attr+src,w);
        src+=20;
    }
    frame();
    for(u8 i=0;i<h;i++)for(u8 j=0;j<w;j++)put(8+j,1+i,tiles[i*w+j],pals[i*w+j]);
}
static void vista(u8 n){
    scene(3,n==2 && run.keys==3?2:1);
    u8 off=n*60+2;
    for(u8 j=0;j<3;j++,off+=20){
        memcpy(tiles+(j<<4),bg+off,16);
        memcpy(pals+(j<<4),attr+off,16);
    }
    if(!n)for(u8 i=0;i<4;i++){
        u8 src=180+(run.weapon<<1)+(i&1)+(i>=2?20:0);
        tiles[48+i]=bg[src];pals[48+i]=attr[src];
    }
    frame();
    for(u8 i=0;i<48;i++){
        u8 p=pals[i]&7;
        if(!n && ((p==2&&!(profile.colors&1)) || (p==1&&!(profile.colors&2)) || (p==5&&!(profile.colors&4))))
            pals[i]&=8;
        put(2+(i&15),1+(i>>4),tiles[i],pals[i]);
    }
    if(!n)for(u8 i=0;i<4;i++)put(3+(i&1),7+(i>>1),tiles[i+48],pals[i+48]);
}
static void roost(void){
    vista(0);
    center(5,profile.colors?"* THE ROOST *":"STEAL BACK DAWN",GOLD);
    word(7,7,arms[run.weapon],INK);
    if(profile.unlocked){put(1,7,188,GOLD);put(18,7,190,GOLD);}
    if(!profile.colors){
        center(10,"HOLD A TO SWING",INK);
        center(11,"B DASH THROUGH",GOLD);center(12,"A FOE TO IGNITE",GOLD);
    }else{
        center(9,style[run.weapon],INK);
        center(11,profile.wins?(run.hard?"UP  ECLIPSE":"UP  DAYBREAK"):"B  TITLE",GOLD);
        center(12,profile.wins?"CHANGE DIFFICULTY":"BEAT THE WATCH",INK);
    }
    center(14,"A  TAKE FLIGHT",GOLD);
    center(16,run.seed?"SELECT REPLAY SEED":"B  BACK",INK);
}
static const char *link(u16 set){
    if((set&0x18)==0x18)return "BURN SPREADS";
    if((set&0x2020)==0x2020)return "BLOCK WIPES SHOTS";
    if((set&0x408)==0x408)return "FROST BURST";
    return 0;
}
static const char * const oath[]={"","FLAME","GHOST","BLOOD"};
static void catalogue(void){
    u16 set=state==BOOK?profile.seen:run.relics;
    if(state==PAUSE && run.visited){
        word(2,2,arms[run.weapon],INK);word(13,2,oath[run.visited],GOLD);
    }else center(2,state==BOOK?"THE SEAL BOOK":arms[run.weapon],GOLD);
    for(u8 i=0;i<16;i++){
        u8 x=2+((i&7)<<1),y=4+((i>>3)<<1);
        if(i==cursor)put(x-1,y,247,GOLD);
        put(x,y,set&(1u<<i)?224+i:CHAR('.'),i==cursor?GOLD:INK);
    }
    if(set&(1u<<cursor)){
        center(8,names[cursor],GOLD);center(9,desc[cursor],INK);
    }else center(8,state==BOOK?"UNDISCOVERED":"NO SEAL",GOLD);
    if(state==BOOK){
        word(2,11,"BEST",INK);number(7,11,profile.best,5,GOLD);
        word(2,12,"DAWNS",INK);number(8,12,profile.wins,3,GOLD);
        word(12,12,"END",INK);number(16,12,(profile.endings&1)+(profile.endings>>1),1,GOLD);
        center(15,"A GUIDE   B BACK",INK);
    }else{
        if(link(set))center(10,link(set),GOLD);
        word(2,12,"SEED",INK);number(7,12,run.seed,5,GOLD);
        put(14,12,255,GOLD);number(15,12,run.keys,1,INK);word(16,12,"/3",INK);
        center(14,"A GUIDE  B RESUME",INK);
        center(16,"SELECT AUDIO",GOLD);
    }
}
static void offer(void){
    center(1,cost?"MINA'S STALL":run.route==HUNT?"HUNTER'S WAX":"WAX SEALS",GOLD);
    put(2,2,246,GOLD);number(3,2,run.cash,2,INK);
    if(cost)word(6,2,"SEAL 4",GOLD);
    put(13,2,240,INK);number(14,2,run.hp,2,INK);
    for(u8 i=0;i<3;i++){
        u8 y=4+3*i,id=offers[i];
        if(cursor==i)put(1,y,247,GOLD);
        put(3,y,id<16?224+id:240,INK);
        word(5,y,names[id],cursor==i?GOLD:INK);
        if(id>=8 && id<16)put(15,y,255,GOLD);
        word(3,y+1,desc[id],INK);
    }
    u8 id=offers[cursor];
    const char *combo=0;
    if(id<16)combo=link(run.relics|(1u<<id));
    if(combo && combo!=link(run.relics))center(13,combo,GOLD);
    else center(13,id>=8 && id<16?"* RARE *":"",GOLD);
    center(15,cursor==2?"A  DRINK":cost?"A  BUY 4":"A  TAKE",GOLD);
    center(16,run.rerolls?"B  FREE REDRAW":"B  REDRAW 3",INK);
}
static void sound_menu(void){
    center(4,"SOUND",GOLD);
    word(5,6,"MUSIC",INK);word(5,9,"EFFECTS",INK);
    word(14,6,profile.music?"ON":"OFF",GOLD);
    word(14,9,profile.sound?"ON":"OFF",GOLD);
    put(3,cursor?9:6,247,GOLD);
    center(13,"A  TOGGLE",INK);center(15,"B  SAVE AND BACK",GOLD);
}
static const char * const notes[5][6]={
    {"THE WICK","HOLD A TO ATTACK","DASH WITH B","CROSS FOE OR SHOT","LIT HITS ARE CRITS","LET GO TO TURN"},
    {"THE GATES","UP AT OPEN DOORS","HUNT  RARE WAX","SHOP  BUY SEALS","WELL  HEAL THREE","BOSS  WIN A HUE"},
    {"THE WATCH","BAIT THE CHARGE","FLANK THE SHIELD","SLIP PAST SHOTS","LIT HITS BREAK","A BOSS GUARD"},
    {"THREE OATHS","ONE PER ASCENT","FLAME  CRIT BLAST","GHOST  DASH OFTEN","BLOOD  HIT HARD","AT HALF HP OR LESS"},
    {"OLD GLASS","THE WATCH SEALED","THE FIRST LIGHT","TO SAVE OUR WINGS","THREE OLD CRACKS","HIDE HIS REASONS"}
};
static void guide(void){
    center(3,notes[cursor][0],GOLD);
    for(u8 i=1;i<6;i++)center(4+i+(i>>1),notes[cursor][i],INK);
    center(14,"A NEXT  B BACK",GOLD);
    if(last==PAUSE)center(16,"SELECT ABANDON",INK);
}
static void results(void){
    u8 lost=state==DEAD;
    vista(lost?1:2);
    center(5,lost?"WICK OUT":run.keys==3?"THE FOURTH HUE":"DAYBREAK",GOLD);
    if(lost){
        center(7,"MINA KEPT A SPARK",INK);
        center(8,"FOR JUST THIS.",INK);
    }else if(run.keys==3){
        center(7,"WE LEFT ONE LAMP",INK);
        center(8,"FOR THE WATCH.",INK);
    }else{
        center(7,"THE WATCH MELTS.",INK);center(8,"OUR WINGS HOLD.",INK);
    }
    word(3,10,"SCORE",INK);number(10,10,run.score,5,GOLD);
    word(3,11,"SEED",INK);number(10,11,run.seed,5,GOLD);
    if(lost){center(14,"A  RETRY",GOLD);center(16,"B  ROOST",INK);}
    else {center(13,run.hard?"ECLIPSE BROKEN":"ECLIPSE AWAITS",INK);center(15,"A  TITLE",GOLD);}
}
static void story(void){
    if(!boss){
        center(5,"STILL WELL",GOLD);
        center(7,"YOUR REFLECTION",INK);
        center(9,region==0?"IS A BUTTERFLY.":region==1?"SMELLS OF SMOKE.":"WAVES GOODBYE.",INK);
        center(12,"+3 HP",GOLD);
    }else if(region==0){
        center(5,"JADE RETURNS",GOLD);
        center(6,"NEEDLE AT ROOST",INK);
        center(8,"SWEAR ONE OATH",INK);
        word(4,10,"<",GOLD);center(10,oath[cursor+1],GOLD);word(15,10,">",GOLD);
        if(!cursor){center(12,"CRITICAL HITS",INK);center(13,"+2 TO ALL FOES",INK);}
        else if(cursor==1){center(12,"FAST LONG DASH",INK);center(13,"-1 UNLIT DAMAGE",INK);}
        else {center(12,"HURT TO IGNITE",INK);center(13,"+3 AT HALF HP",INK);}
        center(15,"A  BIND FOR RUN",GOLD);
        return;
    }else if(region==1){
        center(5,"EMBER RETURNS",GOLD);center(7,"VESPER WHISPERS",INK);
        center(9,"WE USED TO FLY",INK);center(10,"INTO THE SUN.",INK);
        center(12,"TALONS AT ROOST",GOLD);
    }else{
        center(5,"VIOLET RETURNS",GOLD);center(7,"THE WATCH KNEELS.",INK);
        center(9,"I STOLE THE DAY",INK);center(10,"TO KEEP YOU SAFE.",INK);
        center(12,run.keys==3?"TAKE HIM HOME":"OPEN THE SKY",GOLD);
    }
    center(15,"A  ONWARD",INK);
}
void draw_panel(void) BANKED {
    if(state==TITLE){
        scene(3,0);
        center(15,run.active?"A  CONTINUE":"A  TAKE FLIGHT",GOLD);
        center(17,"B BOOK  SEL AUDIO",INK);
        show();return;
    }
    if(state==HOME)roost();
    else if(state==DEAD || state==END)results();
    else{
        if(state==STORY)portrait(boss?region:3);
        else if(state==VAULT)portrait(4);
        else if(state==OPTIONS || state==GUIDE)portrait(5);
        else frame();
        switch(state){
        case LOOT:offer();break;
        case BOOK:case PAUSE:catalogue();break;
        case GUIDE:guide();break;
        case STORY:story();break;
        case OPTIONS:sound_menu();break;
        case QUIT:
            center(5,"ABANDON THIS RUN?",GOLD);center(9,"A  END RUN",INK);
            center(12,"B  KEEP PLAYING",GOLD);break;
        case VAULT:
            center(5,"A MEMORY",GOLD);
            center(6,region==0?"A SINGED WING":region==1?"A CHILD'S VEIL":"A FATHER'S KEY",INK);
            word(4,8,"GLASS",GOLD);number(11,8,run.keys,1,GOLD);word(12,8,"/3",GOLD);
            if(run.hp>2){
                center(10,names[offers[0]],GOLD);center(11,desc[offers[0]],INK);
                center(13,"A  PAY TWO HP",GOLD);center(15,"B  LEAVE IT",INK);
            }else center(14,"A  CONTINUE",GOLD);
            break;
        }
    }
    show();
}

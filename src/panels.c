#pragma bank 5
#include "play.h"
static const char * const names[]={"FLINT","HONEY","GALE","ASH","CHOIR","PEARL","SPUR","OIL","FANG","GLASS","RIME","MICA","SILK","THORN","SUN","CROWN","NECTAR"};
static const char * const desc[]={
    "+1 HIT DAMAGE","HEAL +2 MAX HP","FASTER DASH","CRITS BURN","CRIT HITS ALL","BLOCK FIRST HIT","DASH CUTS","ENTER LIT",
    "CRIT HEALS TWICE","+3 HIT +1 HURT","CRITS FREEZE","4TH SWING LIT","STRIKE FASTER","HURT HITS ALL","DOUBLE CRIT UP","LIT KILL STAYS","HEAL TWO HP"};
static void frame(void){
    scene(255,0);
    for(u8 i=1;i<19;i++){put(i,0,248,GOLD);put(i,17,248,GOLD);}
    for(u8 i=1;i<17;i++){put(0,i,249,GOLD);put(19,i,249,GOLD);}
    put(0,0,250,GOLD);put(19,0,251,GOLD);
    put(0,17,252,GOLD);put(19,17,253,GOLD);
}
void draw_panel(void) BANKED {
    if(state==TITLE){
        scene(3,0);
        center(15,run.active?"A  CONTINUE":"A  TAKE FLIGHT",GOLD);
        show();return;
    }
    frame();
    if(state==HOME){
        center(2,"* THE ROOST *",GOLD);
        center(5,"STEAL DAWN BACK",INK);
        center(7,"A  SWING THE HOOK",INK);
        center(9,"B  DASH THROUGH",INK);
        center(10,"A FOE TO IGNITE",INK);
        center(14,"A  FLY",GOLD);
    }else if(state==LOOT){
        center(2,"WAX SEALS",GOLD);
        for(u8 i=0;i<3;i++){
            u8 y=5+3*i,id=offers[i];
            if(cursor==i)put(1,y,247,GOLD);
            put(3,y,id<16?224+id:240,INK);
            word(5,y,names[id],GOLD);word(3,y+1,desc[id],INK);
        }
        center(15,"A  TAKE",GOLD);
    }else if(state==DEAD){
        center(6,"WICK OUT",GOLD);
        center(12,"A  TRY AGAIN",INK);
    }else{
        center(6,"RESTING",GOLD);
        center(12,"START  RESUME",INK);
    }
    show();
}

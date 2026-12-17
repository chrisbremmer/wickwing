#pragma bank 1
#include "play.h"
#include <string.h>
static void change(u8 mode){
    state=mode;cursor=0;age=0;
    draw_panel();
}
static void enter(void){
    age=cleared=0;
    state=PLAY;
    save_game();
    layout();
    music(boss?SONG_BOSS:SONG_JADE+region);
    room();
    render();
}
static void start(void){
    run.active=1;run.hp=run.maxhp=8;
    run.depth=run.route=run.keys=run.flawless=run.visited=0;
    run.cash=0;run.score=run.relics=0;
    run.seed=run.rng=(tick*523u+DIV_REG)|1;
    run.rerolls=1;
    enter();
}
static void home(void){
    run.weapon=run.hard=0;
    music(SONG_HOME);
    change(HOME);
}
static void play(void){
    if(tap&J_START){change(PAUSE);return;}
    ++steps;
    fight_tick(hold,tap);
    if(f.sfx)sfx(f.sfx);
    render();
    if(!f.hp){
        run.active=0;
        if(profile.deaths<255)++profile.deaths;
        if(profile.best<run.score)profile.best=run.score;
        save_game();
        music(SONG_DEATH);change(DEAD);
    }else if(!f.alive){
        if(wave){reinforce();sfx(FX_WARN);return;}
        if(!cleared){
            cleared=1;age=0;
            run.hp=f.hp;
            run.score+=boss?500:100;
            run.cash+=run.route==HUNT?4:2;
            exits();sfx(FX_DOOR);
        }else if(age>8 && f.y<=47 && hold&J_UP){
            if(f.x>=28&&f.x<=52)door=left;
            else if(f.x>=108&&f.x<=132)door=right;
            else return;
            draw_loot();sfx(FX_PRIZE);change(LOOT);
        }
    }
}
void loop(void) BANKED {
    if(state==PLAY){play();return;}
    if(!tap)return;
    if(state==TITLE){
        if(tap&(J_A|J_START)){
            if(run.active)enter();else home();
        }
    }else if(state==HOME){
        if(tap&(J_A|J_START)) start();
    }else if(state==LOOT){
        if(tap&(J_DOWN|J_UP)){cursor= (cursor+(tap&J_DOWN?1:2))%3;draw_panel();}
        if(tap&J_A){
            award(cursor);
            run.route=door;
            if (run.depth==14){run.active=0;save_game();change(TITLE);return;}++run.depth;
            enter();
        }
    }else if(state==PAUSE){
        if(tap&(J_START|J_B)){state=PLAY;room();render();}
    }else if(state==DEAD && tap&J_A) start();
}

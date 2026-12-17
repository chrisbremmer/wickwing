#pragma bank 1
#include "play.h"
#include "pictures.h"
#include <string.h>

// run is always the room-entry snapshot while the player can open settings.
// Commit combat results only as part of the transition to the next room.
static const u8 eyes[][4]={EYES_OPEN,EYES_SHUT};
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
static void start(u8 replay){
    run.active=1;run.hp=run.maxhp=8;
    run.depth=run.route=run.keys=run.flawless=run.visited=0;
    run.cash=0;run.score=run.relics=0;
    if(!replay)run.seed=(tick*523u+DIV_REG)|1;
    run.rng=run.seed;
    run.rerolls=1;
    enter();
}
static void home(void){
    run.weapon=run.hard=0;
    music(SONG_HOME);
    change(HOME);
}
static void title(void){
    music(SONG_TITLE);
    change(TITLE);
}
static void advance(void){
    ++run.depth;
    run.route=door;
    enter();
}
static void heal(u8 amount){
    run.hp+=amount;
    if(run.hp>run.maxhp)run.hp=run.maxhp;
}
static void reward(void){
    if(boss || run.route==SPRING){
        heal(boss?2:3);
        if(boss){
            profile.colors|=1u<<region;
            if(region<2 && profile.unlocked<=region)profile.unlocked=region+1;
        }
        if(run.depth==14){
            if(profile.wins<255)++profile.wins;
            profile.endings|=run.keys==3?2:1;
            run.score+=run.cash*10u+run.hp*25u+(run.hard?1000:0);
            if(profile.best<run.score)profile.best=run.score;
            run.active=0;
            save_game();
            music(SONG_VICTORY);
        }else music(SONG_HOME);
        change(STORY);
    }else{
        state=LOOT;
        draw_loot();
        sfx(FX_PRIZE);
        change(LOOT);
    }
}
static void leave(void){
    u8 hidden=0;
    if(f.x>=28&&f.x<=52)door=left;
    else if(f.x>=108&&f.x<=132)door=right;
    else if(crack && f.x>=68 && f.x<=92 && f.dash){
        door=left;
        hidden=1;
    }else return;
    run.hp=f.hp;
    run.score+=boss?500:run.route==HUNT?200:100;
    run.cash+=run.route==HUNT?4:2;
    if(run.hp==run.maxhp)run.score+=50;
    if(hidden){
        ++run.keys;
        profile.secrets|=1u<<region;
        run.score+=250;
        state=VAULT;
        draw_loot();
        sfx(FX_SECRET);
        change(VAULT);
    }else reward();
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
            exits();sfx(FX_DOOR);
        }else if(age>8 && f.y<=47 && hold&J_UP) leave();
    }
}
static void move_cursor(u8 n){
    if(tap&(J_DOWN|J_RIGHT|J_A))cursor=cursor+1==n?0:cursor+1;
    else cursor=cursor?cursor-1:n-1;
    sfx(FX_MENU);
    draw_panel();
}
static void loot(void){
    if(tap&15)move_cursor(3);
    else if(tap&J_B){
        if(run.rerolls)--run.rerolls;
        else if(run.cash>=3+cost)run.cash-=3;
        else {sfx(FX_HURT);return;}
        u8 old0=offers[0],old1=offers[1];
        for(u8 n=0;n<6;n++){
            draw_loot();
            if(offers[0]!=old0 && offers[1]!=old1)break;
        }
        sfx(FX_PRIZE);
        draw_panel();
    }else if(tap&J_A){
        if(cursor!=2){
            if(run.cash<cost){sfx(FX_HURT);return;}
            run.cash-=cost;
        }
        award(cursor);
        sfx(FX_BUY);
        advance();
    }
}
static void options(void){
    if(tap&(J_B|J_START|J_SELECT)){save_game();change(last);}
    else if(tap&(J_UP|J_DOWN))move_cursor(2);
    else if(tap&(J_LEFT|J_RIGHT|J_A)){
        if(cursor)profile.sound^=1;else profile.music^=1;
        sfx(FX_MENU);draw_panel();
    }
}
static void pause_menu(void){
    if(tap&(J_START|J_B)){state=PLAY;age=0;room();render();}
    else if(tap&J_SELECT){last=PAUSE;change(OPTIONS);}
    else if(tap&15)move_cursor(16);
    else if(tap&J_A){page=0;last=PAUSE;change(GUIDE);}
}
void loop(void) BANKED {
    if(state==PLAY){play();return;}
    if(state==TITLE && ((tick&127)==110 || (tick&127)==116))
        set_bkg_tiles(9,3,2,2,eyes[(tick&127)==110]);
    if(!tap)return;
    switch(state){
    case TITLE:
        if(tap&(J_A|J_START)){if(run.active)enter();else home();}
        else if(tap&J_B)change(BOOK);
        else if(tap&J_SELECT){last=TITLE;change(OPTIONS);}
        break;
    case HOME:
        if(tap&(J_A|J_START)) start(0);
        else if(tap&J_B)title();
        else if(tap&J_SELECT && run.seed)start(1);
        else if(tap&(J_LEFT|J_RIGHT)){
            u8 max=profile.unlocked>2?2:profile.unlocked;
            if(tap&J_LEFT)run.weapon=run.weapon?run.weapon-1:max;
            else run.weapon=run.weapon==max?0:run.weapon+1;
            sfx(FX_MENU);draw_panel();
        }else if(tap&(J_UP|J_DOWN) && profile.wins){run.hard^=1;sfx(FX_MENU);draw_panel();}
        break;
    case VAULT:
        if(tap&J_A){if(run.hp>2){run.hp-=2;award(0);}reward();}
        else if(tap&J_B)reward();
        break;
    case LOOT: loot();break;
    case PAUSE: pause_menu();break;
    case OPTIONS: options();break;
    case DEAD: if(tap&J_A)start(0);else if(tap&(J_B|J_START))home();break;
    case STORY:
        if(run.depth==4 && tap&15)move_cursor(3);
        else if(tap&(J_A|J_START)){
            if(run.depth==4){run.visited=cursor+1;sfx(FX_SECRET);}
            if(run.depth==14)change(END);else advance();
        }
        break;
    case END: if(tap&(J_A|J_B|J_START))title();break;
    case BOOK:
        if(tap&J_B)title();
        else if(tap&15)move_cursor(16);
        else if(tap&J_A){page=0;last=TITLE;change(GUIDE);}
        break;
    case GUIDE:
        if(tap&J_START && last==PAUSE){state=PLAY;age=0;room();render();}
        else if(tap&J_B)change(last);
        else if(tap&J_SELECT && last==PAUSE)change(QUIT);
        else if(tap&(J_RIGHT|J_LEFT|J_A))move_cursor(5);
        break;
    case QUIT:
        if(tap&J_A){run.active=0;save_game();title();}
        else if(tap&J_B)change(PAUSE);
        break;
    }
}

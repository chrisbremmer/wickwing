#include "play.h"
#include "pictures.h"
#include <string.h>

u8 state, cursor, region, variant, cleared, left, right, crack, boss, hold, tap, age, door, offers[3], cost, last, page, flash;
u16 tick, steps;
u8 wave;
u8 bg[360],attr[360];
static u8 loaded,pending=255,active_pal=255;
extern const u8 letters[];
static const u16 ink[] = {
    RGB(2,2,5),RGB(7,9,15),RGB(30,7,10),RGB(26,31,29),
    RGB(2,2,5),RGB(13,8,10),RGB(26,13,5),RGB(31,26,12)
};
void init_video(void) {
    DISPLAY_OFF;
    HIDE_WIN;
    LCDC_REG &= ~LCDCF_BG8000;
    SPRITES_8x16;
    SHOW_BKG;
    SHOW_SPRITES;
    loaded = 255;
    SWITCH_ROM(6);
    set_sprite_palette(0,8,objpal);
    set_sprite_data(0,128,obj0);
    VBK_REG=1;
    set_sprite_data(0,128,obj1);
    VBK_REG=0;
    // Keep portraits and menu vistas in the second tile bank permanently.
    SWITCH_ROM(10);
    VBK_REG=1;
    set_bkg_data(0,128,pic3.extra);
    set_bkg_data(128,128,pic3.extra+2048);
    VBK_REG=0;
    SWITCH_ROM(12);
    set_bkg_palette(6,2,ink);
    set_bkg_data(0,1,letters);
    set_bkg_data(160,96,letters);
    SWITCH_ROM(1);
}

// Only fixed ROM code may switch underneath the program counter.
void scene(u8 id,u8 v) {
    u8 old=CURRENT_BANK;

    if(id==255) {
        memset(bg,0,sizeof(bg)); memset(attr,6,sizeof(attr));
        return;
    }
    SWITCH_ROM(6);
    const Picture *p=pics[id];
    SWITCH_ROM(7+id);
    // Visible menus only use the blank tile, font and VRAM bank 1.
    // The arena and title are always reached through such a menu.
    pending=id;
    if(loaded!=id && (id!=3 || !v)){
        loaded=id;
        set_bkg_data(1,127,p->tiles+16);
        set_bkg_data(128,32,p->tiles+2048);
    }
    memcpy(bg,p->map[v],360);
    memcpy(attr,p->attr[v],360);
    SWITCH_ROM(old);
}
void put(u8 x,u8 y,u8 tile,u8 pal) {
    u16 i=y*20u+x;
    bg[i]=tile;
    attr[i]=pal;
}
void word(u8 x,u8 y,const char *s,u8 pal) {
    while (*s && x<20) put(x++,y,CHAR(*s++),pal);
}
void center(u8 y,const char *s,u8 pal) {
    u8 len=strlen(s);
    word((20-len)>>1,y,s,pal);
}
void number(u8 x,u8 y,u16 value,u8 digits,u8 pal) {
    while(digits){
        put(x+(--digits),y,CHAR('0')+value%10,pal);
        value/=10;
    }
}
// Compose behind the currently displayed map. Never blank the LCD after boot.
void show(void) {
    u8 old=CURRENT_BANK;
    u8 *back=(LCDC_REG&LCDCF_BG9C00)?(u8*)0x9800:(u8*)0x9c00;
    set_tiles(0,0,20,18,back,bg);
    VBK_REG=1;
    set_tiles(0,0,20,18,back,attr);
    VBK_REG=0;
    for(u8 i=0;i<40;i++)hide_sprite(i);
    if(LCDC_REG&LCDCF_ON)vsync();
    move_bkg(0,0);
    if(active_pal!=pending){
        SWITCH_ROM(6);
        const Picture *p=pics[pending];
        SWITCH_ROM(7+pending);
        set_bkg_palette(0,6,p->pal);
        SWITCH_ROM(old);
        active_pal=pending;
    }
    LCDC_REG^=LCDCF_BG9C00;
    DISPLAY_ON;
}

u8 peak,late;
void main(void) {
    if(_cpu!=CGB_TYPE) while(1) vsync();
    cpu_fast();
    init_video();
    load_game();
    state=TITLE;
    music(SONG_TITLE);
    draw_panel();
    while(1) {
        vsync();
        SCX_REG=state==PLAY && f.shake?(tick&1?1:255):0;
        ++tick;
        if(age!=255) ++age;
        u8 old=hold;
        hold=joypad();
        tap=hold&~old;
        sound_tick();
        loop();
        if(state==PLAY && age>2 && !cleared){
            u8 line=LY_REG;
            if(line<144 && line>peak) peak=line;
            if(line>=140) ++late;
        }
    }
}

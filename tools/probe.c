#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>
volatile uint16_t ticks;
volatile uint8_t lastline,peak;
uint8_t x[12],y[12],s;
void main(void){
 cpu_fast();
 SPRITES_8x16;SHOW_SPRITES;
 while(1){
  vsync();
  ++ticks;
  for(uint8_t i=0;i<12;++i){
   x[i]=(x[i]+i+1)&127;
   y[i]=(y[i]+(i&3))&127;
   if((uint8_t)(x[i]-x[0]+8)<16 && (uint8_t)(y[i]-y[0]+8)<16) s++;
   move_sprite(i+i,x[i]+8,y[i]+16);
   move_sprite(i+i+1,x[i]+16,y[i]+16);
  }
  lastline=LY_REG;
  if(lastline<144&&lastline>peak)peak=lastline;
 }
}

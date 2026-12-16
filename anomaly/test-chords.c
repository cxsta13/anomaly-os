#include "internal.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
static int32_t buf[256];static uint32_t ms;
extern void performance_tick(uint32_t);
void run(int n){while(n--){performance_tick(ms+=3);h1_render(buf,128);if(ms%30==0)h1_frame(ms);}}
void tap(int k){h1_button(k,1);h1_button(k,0);run(3);}
void edit(int k){h1_button(4,1);tap(k);h1_button(4,0);run(3);}
void set(int i,int v){h1_control_set(i+3,v);run(3);assert(h1_control(i+3,0,0,0,0)==v);}
int on(int n){for(int i=0;i<8;i++)if(voices[i].stage&&voices[i].gate&&voices[i].note==n)return 1;return 0;}
void key(int n,int down){h1_key(n,down);run(4);}
void chord(int k,int n){set(2,k);set(3,1);for(int i=0;i<3;i++){h1_midi(0x90,n+i*4,100);run(6);h1_midi(0x80,n+i*4,0);run(6);}tap(7);assert(ch_dirty());}
int main(){
 h1_init(44100);run(60);edit(8);set(0,1);for(int b=0;b<4;b++){set(1,b);for(int i=0;i<7;i++)chord(i,40+i+7*b);}
 unsigned char data[200];memcpy(data,ch_data(),200);assert(data[199-5]==67);
 h1_init(44100);ch_load(data,200);run(80);assert(!memcmp(data,ch_data(),200));edit(8);set(0,1);tap(6);
 tap(10);key(0,1);key(0,0);assert(on(40)&&on(44)&&on(48));
 key(7,1);assert(on(60));tap(13);assert(on(60)&&!on(72)&&on(40));
 key(1,1);key(1,0);assert(on(41)&&on(45)&&on(49)&&!on(40)&&on(60));
 key(7,0);assert(!on(60));key(7,1);assert(on(72));edit(13);assert(on(42)&&on(72)&&!on(41));
 tap(10);assert(!on(42)&&on(72));key(7,0);assert(!on(72));
 h1_midi(0x90,53,96);run(4);assert(on(41));h1_midi(0x80,53,0);run(4);assert(!on(41));
 edit(8);edit(8);set(1,120);key(0,1);assert(on(41)&&!on(45));key(0,0);run(130);assert(!on(45)&&!on(49));
 edit(8);set(3,1);tap(7);assert(((const uint8_t*)ch_data())[4]==0);
 puts("28 slots, storage round trip, hold, solo, octave, chord switch, transpose, MIDI, strum cancellation, clear OK");
}

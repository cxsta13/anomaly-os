extern void smk_note(int,int),smk_setup(void),smk_fade(int,int,int),smk_wheel(int,int);
#include "internal.h"
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
static int32_t buf[256];static uint32_t ms;
extern void performance_tick(uint32_t);
static void run(int n){while(n--){performance_tick(ms+=3);h1_render(buf,128);if(ms%30==0)h1_frame(ms);}}
static void tap(int b){h1_button(b,1);h1_button(b,0);run(3);}
static void combo(int b){h1_button(H1_BTN_EDIT,1);tap(b);h1_button(H1_BTN_EDIT,0);run(3);}
static void hold_save(){h1_button(H1_BTN_SAVE,1);run(180);h1_button(H1_BTN_SAVE,0);run(3);}
static void k(int i,int v){h1_control_set(H1_ENC_K1+i,v);run(2);}
static void midi(int n,int on){h1_midi(on?0x90:0x80,n,on?100:0);run(3);}
static void key(int n,int on){smk_note(n+5,on*110);run(3);}
static int count(int inst){int c=0;for(int i=0;i<NVOICE;i++)c+=voices[i].stage&&voices[i].gate&&PART_INST(voices[i].part)==inst;return c;}
static int note(int inst,int n){for(int i=0;i<NVOICE;i++)if(voices[i].stage&&voices[i].gate&&PART_INST(voices[i].part)==inst&&voices[i].note==n)return 1;return 0;}
static void modes(int m){tap(H1_BTN_HOME);hold_save();assert(h1_page()==PG_PARTS);k(0,m);assert(eng_perf_mode()==m);}
int main(void){
 h1_init(44100);smk_setup();run(80);
 int order[]={0,10,1,2,3,4,5,6,8,9,11,13,7,15,12,14};
 for(int j=0;j<16;j++){assert(st.inst==order[j]);h1_encoder(H1_ENC_ALGO,1);run(10);}
 h1_control_set(H1_ENC_ALGO,3);run(30);
 for(int i=0;i<53;i++){
    smk_note(i,45+i);run(4);assert(note(3,i<37?48+i:53+i-37));
    smk_note(i,0);run(4);assert(!count(3));
 }
 smk_fade(0,2,127);assert(st.rack[3][2][3]==100);
 smk_wheel(4096,64);assert(eng_bend==1 && eng_wheel>.49f);
 smk_wheel(0,0);
 modes(PERF_LAYER);k(3,13);tap(H1_BTN_HOME);
 modes(PERF_CHORD);assert(st.inst==3);combo(H1_BTN_ARP);assert(h1_page()==PG_CH);
 k(2,0);k(3,1);for(int i=0;i<5;i++){midi(48+i*3,1);midi(48+i*3,0);}tap(H1_BTN_SAVE);
 assert(((const uint8_t *)ch_data())[4]==4);
 k(2,1);k(3,1);for(int i=0;i<4;i++){midi(50+i*3,1);midi(50+i*3,0);}tap(H1_BTN_SAVE);
 tap(H1_BTN_HOME);tap(H1_BTN_PLAY);key(0,1);key(0,0);
 assert(count(3)==4&&count(13)==0);
 key(7,1);assert(note(13,60));key(9,1);assert(count(13)==1&&note(13,62));
 key(9,0);assert(note(13,60)&&count(13)==1);
 combo(H1_BTN_SAVE);assert(st.inst==13&&count(3)==4&&note(13,60));k(2,85);
 tap(H1_BTN_OCTUP);assert(note(13,60)&&count(3)==4);
 smk_note(38,96);run(3);smk_note(38,0);run(3);assert(note(3,50)&&!note(3,48)&&note(13,60));
 key(7,0);assert(!count(13));key(7,1);assert(note(13,72));
 tap(H1_BTN_PLAY);assert(!count(3)&&note(13,72));key(7,0);assert(!count(13));
puts("SMK37 keys, pads, order, chord/lead and octave PASS");}

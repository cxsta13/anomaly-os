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
static int draw_event;
static void draw_note(void){
    if(draw_event){int v=draw_event;draw_event=0;smk_note(12,v>0?96:0);}
}
int main(void){
 h1_init(44100);smk_setup();run(80);
 int order[]={0,10,11,5,8,2,4,3,1,6,7,13,9,12,14};
 for(int j=0;j<NINST;j++){assert(st.inst==order[j]);h1_encoder(H1_ENC_ALGO,1);run(10);}
 h1_control_set(H1_ENC_ALGO,7);run(30);
 h1_while_drawing(draw_note);
 for(int i=0;i<32;i++){
    draw_event=(i&1)?-1:1;
    h1_frame(ms+=21);assert(draw_event==0);
    h1_render(buf,128);assert(note(3,60)==!(i&1));
 }
 h1_while_drawing(0);
 for(int i=0;i<53;i++){
    smk_note(i,45+i);run(4);assert(note(3,i<37?48+i:53+i-37));
    smk_note(i,0);run(4);assert(!count(3));
 }
 smk_fade(0,2,127);assert(st.rack[3][2][3]==100);
 smk_wheel(4096,64);assert(bend_in[0]>.49f && bend_in[1]<.51f && wheel_in[0]>.49f && wheel_in[1]>.49f);
 smk_wheel(0,0);
 tap(H1_BTN_SEL);tap(H1_BTN_SEL);assert(h1_page()==PG_PLAY);
 k(2,4);k(3,19);smk_note(12,100);run(3);assert(note(3,67));
 for(int i=0;i<NVOICE;i++)if(voices[i].gate)assert(voices[i].vel==50);
 k(3,12);smk_note(12,0);run(3);assert(!count(3));k(2,0);
 tap(H1_BTN_SEL);k(1,12);smk_wheel(-8192,127);assert(bend_range==12&&bend_in[1]==-1&&wheel_in[0]==1);
 smk_wheel(0,0);tap(H1_BTN_HOME);
 modes(PERF_LAYER);k(3,11);tap(H1_BTN_HOME);
 modes(PERF_CHORD);assert(st.inst==3);combo(H1_BTN_ARP);assert(h1_page()==PG_CH);
 k(2,0);k(3,1);for(int i=0;i<5;i++){midi(48+i*3,1);midi(48+i*3,0);}tap(H1_BTN_SAVE);
 assert(((const uint8_t *)ch_data())[4]==5);
 k(2,1);k(3,1);for(int i=0;i<4;i++){midi(50+i*3,1);midi(50+i*3,0);}tap(H1_BTN_SAVE);
 tap(H1_BTN_HOME);for(int i=0;i<7;i++){
    key(i,1);assert(!count(3)&&note(13,53+i));key(i,0);
    midi(53+i,1);assert(!count(3)&&note(13,53+i));midi(53+i,0);
 }
 tap(H1_BTN_PLAY);smk_note(37,100);run(3);smk_note(37,0);run(3);
 assert(count(3)==5&&count(13)==0);
 key(7,1);assert(note(13,60));key(9,1);assert(count(13)==1&&note(13,62));
 key(9,0);assert(note(13,60)&&count(13)==1);
 combo(H1_BTN_SAVE);assert(st.inst==13&&count(3)==5&&note(13,60));k(2,85);
 tap(H1_BTN_OCTUP);assert(note(13,60)&&count(3)==5);
 smk_note(38,96);run(3);smk_note(38,0);run(3);assert(note(3,50)&&!note(3,48)&&note(13,60));
 key(7,0);assert(!count(13));key(7,1);assert(note(13,72));
 tap(H1_BTN_PLAY);assert(!count(3)&&note(13,72));key(7,0);assert(!count(13));
puts("SMK37 keys, pads, order, chord/lead and octave PASS");}

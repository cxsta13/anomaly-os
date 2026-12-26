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
static void key(int n,int on){h1_key(n,on);run(3);}
static int count(int inst){int c=0;for(int i=0;i<NVOICE;i++)c+=voices[i].stage&&voices[i].gate&&PART_INST(voices[i].part)==inst;return c;}
static int note(int inst,int n){for(int i=0;i<NVOICE;i++)if(voices[i].stage&&voices[i].gate&&PART_INST(voices[i].part)==inst&&voices[i].note==n)return 1;return 0;}
static void modes(int m){tap(H1_BTN_HOME);hold_save();assert(h1_page()==PG_PARTS);k(0,m);assert(eng_perf_mode()==m);}
static void ppm(const char *name){
 for(int j=0;j<20;j++)h1_frame(ms+=20);
 FILE *f=fopen(name,"wb");if(!f)return;fprintf(f,"P6\n240 240\n255\n");
 const uint8_t *px=h1_framebuffer();const uint16_t *pal=h1_palette();
 for(int i=0;i<240*240;i++){uint16_t c=pal[px[i]];unsigned char rgb[3]={((c>>11)&31)*255/31,((c>>5)&63)*255/63,(c&31)*255/31};fwrite(rgb,1,3,f);}fclose(f);
}

static int host, ticks;
static void usb(int state){host=state;}
static void out(uint8_t s,uint8_t a,uint8_t b){if(s==248)ticks++;}
static void hold(int b){h1_button(b,1);run(190);h1_button(b,0);run(4);}
int main(){
 h1_init(44100);h1_usb_host_fn(usb);h1_midi_out(out);run(30);
 int oct=st.octave;
 for(int i=0;i<2;i++){h1_button(12,1);run(8);h1_button(13,1);run(380);h1_button(12,0);h1_button(13,0);assert(host==1-i&&st.octave==oct);}
 tap(1);k(2,2);k(3,80);assert(glide[st.inst][0]==2&&glide[st.inst][1]==80&&!st.keys[3]);
 tap(6);hold(5);assert(h1_page()==PG_SYNC);k(0,1);k(2,1);ticks=0;run(1000);assert(ticks>=107&&ticks<=109);
 tap(6);h1_control_set(1,7);run(60);modes(PERF_LAYER);tap(6);
 for(int i=0;i<4;i++)tap(1);assert(h1_page()==PG_MIDI2);k(0,1);k(1,2);
 midi(60,1);assert(count(3)==1&&count(13)==0);h1_midi(0x91,66,90);run(8);assert(count(3)==1&&count(13)==1);
 midi(60,0);h1_midi(0x81,66,0);run(8);assert(!count(3)&&!count(13));
 hold(10);assert(h1_page()==PG_PMIX&&!st.keys[3]);hold(10);assert(h1_page()==PG_MIXCTL);k(2,25);assert(mixctl[2]==25);k(3,1);assert(perf_inst[0]==13);
 tap(6);k(0,88);h1_button(6,1);tap(2);h1_button(6,0);assert(KNOBS_NOW(13)[0]==23);
 perf_matrix[13][0][2]=8;h1_button(6,1);tap(4);h1_button(6,0);run(10);assert(perf_matrix[13][0][2]==100);
 k(0,88);h1_button(6,1);tap(5);h1_button(6,0);run(8);assert(KNOBS_NOW(13)[0]==88);
 h1_button(6,1);tap(5);h1_button(6,0);run(8);assert(KNOBS_NOW(13)[0]==23 && perf_mode==PERF_SINGLE);
 puts("USB role callback, OCT, glide, clock, channels, mixer, swap and macro reset PASS");
}

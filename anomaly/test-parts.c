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
static int velocity(int inst,int n){
 for(int i=0;i<NVOICE;i++)if(voices[i].stage&&voices[i].gate&&PART_INST(voices[i].part)==inst&&voices[i].note==n)return voices[i].vel;
 return -1;
}
static void modes(int m){tap(H1_BTN_HOME);hold_save();assert(h1_page()==PG_PARTS);k(0,m);assert(eng_perf_mode()==m);}
static void ppm(const char *name){
 for(int j=0;j<20;j++)h1_frame(ms+=20);
 FILE *f=fopen(name,"wb");if(!f)return;fprintf(f,"P6\n240 240\n255\n");
 const uint8_t *px=h1_framebuffer();const uint16_t *pal=h1_palette();
 for(int i=0;i<240*240;i++){uint16_t c=pal[px[i]];unsigned char rgb[3]={((c>>11)&31)*255/31,((c>>5)&63)*255/63,(c&31)*255/31};fwrite(rgb,1,3,f);}fclose(f);
}
int main(int argc,char**argv){
 h1_init(44100);run(30);h1_control_set(H1_ENC_ALGO,7);run(30);
 h1_control_set(H1_ENC_ALGO,11);run(30);tap(H1_BTN_SEL);tap(H1_BTN_SEL);k(0,1);k(1,1);tap(H1_BTN_HOME);
 midi(60,1);midi(65,1);assert(count(13)==1&&note(13,60));midi(60,0);assert(note(13,65));midi(65,0);
 tap(H1_BTN_SEL);tap(H1_BTN_SEL);k(0,0);k(1,0);tap(H1_BTN_HOME);
 h1_control_set(H1_ENC_ALGO,7);run(30);
 tap(H1_BTN_SEL);tap(H1_BTN_SEL);assert(h1_page()==PG_PLAY);
 k(2,4);k(3,19);key(7,1);assert(velocity(3,67)==64);key(7,0);
 midi(60,1);assert(velocity(3,67)==50);
 k(3,0);h1_midi(0x90,60,0);run(3);assert(!count(3));
 h1_midi(0x90,60,1);run(3);assert(velocity(3,48)==1);midi(60,0);
 midi(5,1);assert(!count(3));midi(5,0);
 k(2,0);k(3,12);midi(60,1);assert(velocity(3,60)==100);midi(60,0);
 tap(H1_BTN_HOME);tap(H1_BTN_SEL);k(0,5);k(1,2);
 int white[]={60,62,64,65,67,69,71,72},fm[]={65,67,68,70,72,73,75,77};
 for(int i=0;i<8;i++){
   midi(white[i],1);assert(note(3,fm[i]));midi(white[i],0);assert(!count(3));
 }
 midi(61,1);assert(note(3,65));midi(60,1);midi(61,0);assert(note(3,65));midi(60,0);assert(!count(3));
 for(int sc=8;sc<=13;sc++){
    k(1,sc);assert(st.keys[1]==sc);
    for(int i=0;i<8;i++){midi(white[i],1);assert(count(3)==1);midi(white[i],0);assert(!count(3));}
 }
 k(1,2);
 key(7,1);assert(note(3,65));k(0,3);key(7,0);assert(!count(3));
 midi(60,1);assert(note(3,63));k(1,0);midi(60,0);assert(!count(3));
 k(0,0);tap(H1_BTN_HOME);
 modes(PERF_LAYER);k(3,11);assert(perf_inst[0]==3 && perf_inst[1]==13);
 if(argc>1)ppm("PARTS.ppm");
 h1_encoder(H1_ENC_SELECT,1);run(5);assert(h1_page()==PG_PMIX);
 if(argc>1)ppm("PART-MIX.ppm");
 k(0,62);k(1,83);k(2,18);k(3,82);
 h1_encoder(H1_ENC_SELECT,1);run(5);assert(h1_page()==PG_PTUNE);
 if(argc>1)ppm("PART-TUNE.ppm");
 k(2,71);k(3,3);tap(H1_BTN_HOME);
 tap(H1_BTN_FX);k(0,1);combo(H1_BTN_SAVE);k(0,0);
 assert(st.rack[3][0][0]==1 && st.rack[13][0][0]==0);
 tap(H1_BTN_FX);k(0,2);k(1,8);k(2,44);k(3,75);
 assert(st.rack[13][1][1]==8 && st.rack[13][1][2]==44 && st.rack[13][1][3]==75);
 assert(st.rack[3][1][0]==0);
 k(0,1);assert(st.rack[13][1][3]<=1);k(0,0);combo(H1_BTN_SAVE);tap(H1_BTN_HOME);
 tap(H1_BTN_SEL);tap(H1_BTN_SEL);k(2,4);k(3,24);
 midi(60,1);assert(velocity(3,72)==50&&velocity(13,72)==50);midi(60,0);
 k(2,0);k(3,12);tap(H1_BTN_HOME);
 int a=KNOBS_NOW(3)[1],b=KNOBS_NOW(13)[1];
 for(int i=0;i<4;i++)midi(60+i*3,1);
 assert(count(3)==4 && count(13)==4);
 combo(H1_BTN_SAVE);assert(st.inst==13);assert(count(3)==4&&count(13)==4);
 k(1,23);assert(KNOBS_NOW(13)[1]==23&&KNOBS_NOW(3)[1]==a);
 tap(H1_BTN_ENV);k(0,40);assert(st.ip[13].env[0]==40);
 combo(H1_BTN_SAVE);assert(st.inst==3&&h1_page()==PG_ENV);k(0,18);assert(st.ip[3].env[0]==18 && st.ip[13].env[0]==40);
 tap(H1_BTN_HOME);combo(H1_BTN_SAVE);k(1,b);
 h1_button(H1_BTN_REC,1);run(40);assert(perf_chaos_mask==3);h1_button(H1_BTN_REC,0);
 assert(count(3)==4&&count(13)==4);
 for(int i=0;i<4;i++)midi(60+i*3,0);
 assert(!count(3)&&!count(13));
 modes(PERF_CHORD);assert(st.inst==3);combo(H1_BTN_ARP);assert(h1_page()==PG_CH);
 k(2,0);k(3,1);for(int i=0;i<5;i++){midi(48+i*3,1);midi(48+i*3,0);}tap(H1_BTN_SAVE);
 assert(((const uint8_t *)ch_data())[4]==4);
 k(2,1);k(3,1);for(int i=0;i<4;i++){midi(50+i*3,1);midi(50+i*3,0);}tap(H1_BTN_SAVE);
 tap(H1_BTN_HOME);tap(H1_BTN_PLAY);key(0,1);key(0,0);
 assert(count(3)==4&&count(13)==0);
 tap(H1_BTN_SEL);k(0,5);k(1,2);
 key(7,1);assert(note(13,65)&&note(3,48));key(7,0);
 midi(64,1);assert(note(13,68));k(0,2);midi(64,0);assert(!count(13));
 midi(54,1);midi(54,0);assert(note(3,50)&&!note(3,48));
 key(0,1);key(0,0);assert(note(3,48));
 k(0,0);k(1,0);tap(H1_BTN_HOME);
 key(7,1);assert(note(13,60));key(9,1);assert(count(13)==1&&note(13,62));
 key(9,0);assert(note(13,60)&&count(13)==1);
 combo(H1_BTN_SAVE);assert(st.inst==13&&count(3)==4&&note(13,60));k(2,85);
 tap(H1_BTN_OCTUP);assert(note(13,60)&&count(3)==4);
 key(1,1);key(1,0);assert(note(3,50)&&!note(3,48)&&note(13,60));
 key(7,0);assert(!count(13));key(7,1);assert(note(13,72));
 tap(H1_BTN_PLAY);assert(!count(3)&&note(13,72));key(7,0);assert(!count(13));
 modes(PERF_LAYER);h1_control_set(H1_ENC_ALGO,9);run(10);assert(st.inst==MAM);
 for(int i=0;i<4;i++)midi(60+i*3,1);
 assert(count(MAM)==1&&count(13)==4);
 for(int i=0;i<4;i++)midi(60+i*3,0);assert(!count(MAM)&&!count(13));
 modes(PERF_SINGLE);assert(st.inst==MAM);midi(48,1);midi(52,1);assert(count(MAM)==1);midi(52,0);assert(note(MAM,48));midi(48,0);
 tap(H1_BTN_HOME);tap(H1_BTN_GLO);tap(H1_BTN_GLO);assert(h1_page()==PG_CHAR);
 for(int i=0;i<4;i++)k(i,80);
 modes(PERF_CHORD);tap(H1_BTN_HOME);tap(H1_BTN_SEL);k(0,5);k(1,2);
 for(int i=0;i<4;i++)combo(H1_BTN_ARP);
 assert(h1_page()==PG_HARM);
 for(int e=1;e<=5;e++){
   k(0,e);k(1,e%3);k(2,e%3);k(3,1);
   for(int i=0;i<7;i++){
     midi(53+i,1);assert(count(perf_inst[0])>0);
     midi(53+i,0);assert(!count(perf_inst[0]));
   }
 }
 puts("PARTS: layer 4+4, A/B live edit + envelope + chaos, 4-note chord learn, mono lead fallback, fixed triggers & OCT, hold, MAMMOTH mono OK");
 return 0;
}

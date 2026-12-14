#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <assert.h>
#include "dsp.h"
static AnDSP d;
static int sample(void){int v=an_sample(&d);assert(abs(v)<=24500);return v;}
int main(void){
 printf("Portable DSP state: %zu bytes\n",sizeof d);assert(sizeof d<96*1024);
 for(int mode=0;mode<AN_ENGINE_COUNT;mode++){
  an_init(&d);an_select(&d,mode);an_trigger(&d,mode,110);int peak=0;int64_t energy=0;
  for(int j=0;j<88200;j++){int s=sample();if(abs(s)>peak)peak=abs(s);energy+=(int64_t)s*s;}
  printf("%s peak=%d energy=%lld\n",an_names[mode],peak,(long long)energy);assert(peak>100);
  an_release(&d);for(int j=0;j<44100;j++)sample();an_panic(&d);for(int j=0;j<1024;j++)assert(sample()==0);
 }
 an_init(&d);d.p.verb=0;d.p.mix=0;d.p.shape=AN_SINE;d.p.depth=60;d.p.lfo2depth=0;an_trigger(&d,0,127);
 uint32_t old=0;int unique=0;for(int j=0;j<4410;j++){sample();if(d.inc!=old){unique++;old=d.inc;}}assert(unique>2000);puts("Continuous pitch increments PASS");
 d.p.echo_sync=4;d.bpm=120;assert(an_delay_ms(&d)==500);d.p.echo_sync=3;assert(an_delay_ms(&d)==375);d.p.echo_sync=6;d.bpm=40;assert(an_delay_ms(&d)==AN_DELAY_MAX_MS);
 an_init(&d);d.p.attack=40;d.p.decay=100;d.p.sustain=40;d.p.release=70;an_trigger(&d,0,127);for(int i=0;i<1764;i++)sample();assert(d.env>=32760&&d.stage==2);for(int i=0;i<4410;i++)sample();assert(d.env>=13100&&d.env<=13110&&d.stage==3);an_release(&d);for(int i=0;i<3090;i++)sample();assert(!d.active);puts("ADSR and BPM division PASS");
 for(int r=1;r<4;r++){
  an_init(&d);d.p.verb=r;d.p.verbmix=100;d.p.verbdecay=100;d.p.mix=0;d.tape=0;an_trigger(&d,0,127);for(int i=0;i<22050;i++)sample();an_release(&d);int tail=0;for(int i=0;i<44100;i++){int s=sample();if(i>10000)tail+=abs(s)>30;}assert(tail>50);printf("Reverb %d tail count %d\n",r,tail);
 }
 an_init(&d);d.p.feedback=105;d.p.depth=100;d.p.color=100;d.p.character=95;d.master=100;d.p.pitch=3500;d.p.motion=300;d.p.mix=100;d.p.heads=3;d.p.verb=3;d.p.verbmix=100;d.p.verbdecay=100;d.mods=AN_CHAOS|AN_THROW|AN_DRIVE|AN_RING;
 an_trigger(&d,0,127);for(int j=0;j<441000;j++){if(j%44100==0)d.p.time=d.p.time==25?1480:25;sample();}an_panic(&d);for(int i=0;i<2048;i++)assert(sample()==0);puts("Max feedback, time sweep and panic PASS");
}

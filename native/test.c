#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <assert.h>
#include "dsp.h"
#include "arp.h"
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
 for(int f=0;f<13;f++){
  an_init(&d);an_select(&d,35);d.p.insert=f;d.p.motionfx=0;d.p.insertamt=100;d.p.resonance=95;d.p.filter=f%4;d.p.verbmix=100;d.p.mod1src=2;d.p.mod1dst=5;d.p.mod1amt=100;d.p.mod2src=0;d.p.mod2dst=6;d.p.mod2amt=100;
  d.anomaly_target=32767;an_trigger(&d,35,127);for(int i=0;i<44100;i++)sample();assert(d.anomaly>1000);d.anomaly_target=0;for(int i=0;i<88200;i++)sample();assert(d.anomaly==0);
  an_panic(&d);for(int i=0;i<128;i++)assert(sample()==0);
 }
 puts("13 insert modes, four filters, matrix, ANOMALY slew and panic PASS");
 an_init(&d);an_select(&d,18);d.p.depth=0;d.p.lfo2depth=0;d.p.drift=0;d.p.glide=0;
 an_note_on(&d,57,127);for(int i=0;i<2304;i++)sample();uint32_t lo=d.voices[0].inc;an_note_on(&d,69,127);for(int i=0;i<2304;i++)sample();assert(d.voices[1].inc>(uint64_t)lo*199/100&&d.voices[1].inc<(uint64_t)lo*201/100);an_note_on(&d,64,100);an_note_on(&d,67,100);for(int i=0;i<4;i++)assert(d.voices[i].gate);an_note_off(&d,69);assert(!d.voices[1].gate&&d.voices[0].gate);puts("Four voice pitch and independent note release PASS");
 an_init(&d);an_select(&d,12);d.p.rise=100;d.p.fall=200;an_note_on(&d,57,127);for(int i=0;i<4410;i++)sample();assert(d.surge_energy==32767&&d.surge_stage==1);for(int i=0;i<44100;i++)sample();assert(d.surge_stage==1);an_note_off(&d,57);assert(d.surge_stage==2);for(int i=0;i<8820;i++)sample();assert(!d.surge_stage&&!d.active);d.bpm=120;assert(an_duration_ms(&d,100,10)==2000);assert(an_duration_ms(&d,100,13)==16000);puts("SURGE key hold, release and sync PASS");
 for(int fx=0;fx<7;fx++){an_init(&d);an_select(&d,18);d.p.motionfx=fx;d.p.motionamt=100;d.p.colorfx=fx%6;d.p.coloramt=100;d.p.decayfx=fx%6;d.p.decayamt=100;d.p.echo_type=fx%5;d.p.mix=100;d.p.fxorder=fx%3;an_note_on(&d,48,127);an_note_on(&d,65,127);for(int i=0;i<88200;i++)sample();an_panic(&d);for(int i=0;i<128;i++)assert(sample()==0);}puts("Rack modes and panic PASS");
 AnArp a;ar_init(&a);a.enabled=1;ar_add(&a,64,100);ar_add(&a,60,110);ar_add(&a,67,120);AnParams p=an_presets[18];p.arpdiv=2;p.arpgate=50;p.arpratchet=1;int note=0,vel=0,events=0,last=-1,offs=0;for(int i=0;i<22048;i++){int ev=ar_sample(&a,&p,120,1,&note,&vel);if(ev>0){int order[]={60,64,67,60};assert(note==order[events]);if(last>=0)assert(i-last==5512);last=i;events++;}else if(ev<0)offs++;}assert(events==4&&offs==4);
 ar_clear(&a);ar_add(&a,60,100);p.arpratchet=2;p.arpprob=0;for(int i=0;i<11025;i++)assert(ar_sample(&a,&p,120,1,&note,&vel)<=0);puts("Sample-clocked ARP order, division, gate and probability PASS");

}

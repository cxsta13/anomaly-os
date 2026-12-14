#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <assert.h>
#include "dsp.h"
static AnDSP d;
int main(void){
  printf("Portable DSP state: %zu bytes\n",sizeof d);
  assert(sizeof d<96*1024);
  for(int mode=0;mode<6;mode++){
    an_init(&d);d.p=an_presets[mode];an_trigger(&d,mode,110);
    int peak=0;int64_t energy=0;for(int j=0;j<88200;j++){int s=an_sample(&d);assert(abs(s)<=24500);if(abs(s)>peak)peak=abs(s);energy+=(int64_t)s*s;}
    printf("%s peak=%d energy=%lld\n",an_names[mode],peak,(long long)energy);assert(peak>100);
    an_release(&d);for(int j=0;j<44100;j++)an_sample(&d);
    an_panic(&d);for(int j=0;j<1024;j++)assert(an_sample(&d)==0);
  }
  an_init(&d);d.p.feedback=108;d.p.depth=100;d.p.color=100;d.p.character=100;d.p.master=100;d.p.pitch=48;d.p.motion=300;d.p.mix=100;d.mods=AN_CHAOS|AN_THROW|AN_DRIVE|AN_RING;
  an_trigger(&d,3,127);
  for(int j=0;j<441000;j++){if(j%44100==0)d.p.time=d.p.time==35?1000:35;assert(abs(an_sample(&d))<=24500);}
  puts("Max feedback, time sweep, and panic passed");
}

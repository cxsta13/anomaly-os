#ifndef AN_ARP_H
#define AN_ARP_H
#include "dsp.h"
typedef struct {
 uint8_t notes[27],vel[27],count,enabled,latch,position,ratleft,stepnote,stepvel;
 uint16_t turing;uint32_t next,off,interval,rng,step;
} AnArp;
void ar_init(AnArp*a);
void ar_clear(AnArp*a);
void ar_add(AnArp*a,int note,int vel);
void ar_remove(AnArp*a,int note);
int ar_sample(AnArp*a,const AnParams*p,int bpm,int synth,int*note,int*vel);
#endif

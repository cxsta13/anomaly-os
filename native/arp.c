#include "arp.h"
static uint32_t rnd(AnArp*a){uint32_t r=a->rng;r^=r<<13;r^=r>>17;r^=r<<5;return a->rng=r;}
void ar_init(AnArp*a){unsigned char*p=(unsigned char*)a;for(unsigned i=0;i<sizeof(*a);i++)p[i]=0;a->rng=0x3537c9a1;a->turing=0x95;}
void ar_clear(AnArp*a){a->count=a->position=a->ratleft=0;a->next=a->off=a->step=0;}
void ar_add(AnArp*a,int note,int vel){
 for(int i=0;i<a->count;i++)if(a->notes[i]==note){a->vel[i]=(uint8_t)vel;return;}
 if(a->count<27){a->notes[a->count]=(uint8_t)note;a->vel[a->count++]=(uint8_t)vel;if(a->count==1){a->next=0;a->position=0;a->step=0;}}
}
void ar_remove(AnArp*a,int note){
 if(a->latch)return;
 for(int i=0;i<a->count;i++)if(a->notes[i]==note){for(int j=i;j<a->count-1;j++){a->notes[j]=a->notes[j+1];a->vel[j]=a->vel[j+1];}a->count--;break;}
 if(!a->count){a->next=0;a->ratleft=0;}
}
static int sorted_index(const AnArp*a,int pos){for(int i=0;i<a->count;i++){int order=0;for(int j=0;j<a->count;j++)if(a->notes[j]<a->notes[i])order++;if(order==pos)return i;}return 0;}
/* Return +1 note-on, -1 gate off, 0 no new event. Sample-accurate internal tempo. */
int ar_sample(AnArp*a,const AnParams*p,int bpm,int synth,int*note,int*vel){
 if(!a->enabled)return 0;
 int release=a->off&&!--a->off;
 if(!a->count)return release?-1:0;
 if(a->next&&--a->next)return release?-1:0;
 if(!a->ratleft){
  int divs[5]={1,2,4,8,3};uint32_t base=AN_RATE*60u/(uint32_t)(bpm*divs[p->arpdiv]);
  int sw=(int)(base*(uint32_t)p->arpswing/100);base=(uint32_t)((int)base+((a->step&1)?-sw:sw));
  a->step++;a->ratleft=(uint8_t)p->arpratchet;a->interval=base/a->ratleft;
  int oct=synth?p->arpoct:1,total=a->count*oct,pos=a->position++;
  if(p->arpmode==2){int span=total>1?total*2-2:1;pos%=span;if(pos>=total)pos=span-pos;}
  else if(p->arpmode==3)pos=(int)(rnd(a)%(uint32_t)total);
  else if(p->arpmode==5){uint32_t bit=(a->turing>>7)&1;if((rnd(a)&31)==0)bit^=1;a->turing=(uint16_t)(((a->turing<<1)|bit)&255);pos=a->turing%total;}
  else {pos%=total;if(p->arpmode==1)pos=total-1-pos;}
  int idx=p->arpmode==4?pos%a->count:sorted_index(a,pos%a->count);
  int n=a->notes[idx]+(synth?12*(pos/a->count):0);a->stepnote=(uint8_t)(n>127?127:n);a->stepvel=a->vel[idx];
  if((rnd(a)%100)>=(unsigned)p->arpprob)a->stepvel=0;
 }
 a->ratleft--;a->next=a->interval;if(!a->stepvel){a->off=0;return -1;}
 *note=a->stepnote;*vel=a->stepvel;a->off=a->interval*(uint32_t)p->arpgate/100u;if(!a->off)a->off=1;
 return 1;
}

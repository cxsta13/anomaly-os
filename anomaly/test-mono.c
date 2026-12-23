#include "internal.h"
#include <assert.h>
#include <stdio.h>
static int32_t b[256];
static void run(int n){while(n--)h1_render(b,128);}
static void note(int n,int on,int want){
 h1_midi(on?144:128,n,on?120:0);run(8);
 int got=-1;
 for(int i=0;i<NVOICE;i++)if(voices[i].gate&&voices[i].stage){assert(got<0);got=voices[i].note;}
 if(got!=want)fprintf(stderr,"%d -> %d wanted %d\n",n,got,want);
 assert(got==want);
}
int main(void){
 h1_init(44100);h1_control_set(H1_ENC_ALGO,MAM);run(90);
 for(int p=0;p<3;p++){
 mamm[0][5][0]=p;
 note(48,1,48);note(55,1,p==1?48:55);note(43,1,p==2?55:43);note(43,0,p==1?48:55);note(55,0,48);note(48,0,-1);
 }
 for(int a=0;a<8;a++){
 h1_control_set(H1_ENC_PRESET,a);run(8);
 for(int j=0;j<4;j++)h1_control_set(3+j,100);
 mamm[a][4][3]=100;note(45,1,45);run(400);note(45,0,-1);run(150);
 }
 puts("mono priority, return, release and extremes OK");
}

#include "h1.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
int main(int argc,char**argv){
 int inst=atoi(argv[1]),algo=atoi(argv[2]); int32_t buf[128*2]; uint64_t sum=0;uint32_t hash=2166136261u;int peak=0;
 h1_init(44100);const int pos[]={0,8,5,7,6,3,9,10,4,12,1,2,13,11,14};h1_control_set(H1_ENC_ALGO,pos[inst]);h1_control_set(H1_ENC_PRESET,algo);
 h1_midi(0x90,60,127);
 for(int j=0;j<660;j++){if(j==300)h1_midi(0x80,60,0);h1_render(buf,128);
 for(int k=0;k<256;k++){int x=buf[k];if(abs(x)>peak)peak=abs(x);sum+=(uint64_t)abs(x);hash=(hash^(uint32_t)x)*16777619u;}
 if(j%100==0)h1_frame(j*3);
 }
 printf("%s %s %d %llu %08x\n",h1_instrument_name(inst),h1_algo_name(inst,algo),peak,(unsigned long long)sum,hash);
 return peak<1000 || peak>8388608;
}

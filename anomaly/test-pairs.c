#include "internal.h"
#include <stdio.h>
#include <assert.h>
#include <time.h>
static int32_t buf[256];
static void render(int n){while(n--)h1_render(buf,128);}
static int count(int inst){int n=0;for(int i=0;i<NVOICE;i++)n+=voices[i].stage&&voices[i].gate&&PART_INST(voices[i].part)==inst;return n;}
static int ismono(int inst){return inst==MAM||inst==INST_DUB;}
int main(){
 int pairs=0;clock_t start=clock();
 for(int a=0;a<NINST;a++)for(int b=0;b<NINST;b++)if(a!=b){
  h1_init(44100);perf_mode=1;perf_inst[0]=a;perf_inst[1]=b;st.inst=a;
  for(int j=0;j<4;j++)KNOBS_NOW(a)[j]=KNOBS_NOW(b)[j]=(a+b)%2?0:100;
  eng_post_perf(1,a,b);render(4);
  for(int j=0;j<4;j++){eng_post_note(1,60+j*4,105,1);render(2);}
  assert(count(a)==(ismono(a)?1:4));assert(count(b)==(ismono(b)?1:4));
  render(32);
  for(int j=0;j<4;j++)eng_post_note(0,60+j*4,0,1);
  render(4);assert(!count(a)&&!count(b));pairs++;
 }
 printf("%d ordered engine combinations, extreme macros, allocation and releases OK; %.2fs host CPU\n",pairs,(double)(clock()-start)/CLOCKS_PER_SEC);
}

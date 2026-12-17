#include "internal.h"
#include <stdio.h>
#include <assert.h>
extern void fx_block(f32*,f32*,const InstParams*,f32,int,int);
int main(void){
 h1_init(44100);
 for(int j=0;j<2;j++){st.rack[j][2][0]=1;st.rack[j][2][1]=0;st.rack[j][2][3]=100;st.rack[j][3][0]=1;st.rack[j][3][3]=80;}
 int tail=0;
 for(int i=0;i<3000;i++)for(int j=0;j<2;j++){
 f32 l[CTRL]={0},r[CTRL]={0};
 if(i==100&&!j)l[0]=r[0]=.5f;
 fx_block(l,r,&st.ip[j],90,j,j);
 for(int k=0;k<CTRL;k++){
 if(j){if(l[k]>1e-10f||l[k]<-1e-10f||r[k]>1e-10f||r[k]<-1e-10f){printf("%d %g %g\n",i,l[k],r[k]);return 1;}}
 else if(i>101&&(l[k]>1e-10f||l[k]<-1e-10f||r[k]>1e-10f||r[k]<-1e-10f))tail++;
 }}
 assert(tail);puts("A impulse and wet tail, B silent: PASS");
}

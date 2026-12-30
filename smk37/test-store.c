// SPDX-License-Identifier: GPL-3.0-only
#include "internal.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#define FL_DATA_LO 0x9d000u
#define FL_DATA_HI 0xbb000u
static unsigned char nor[FL_DATA_HI];
static int flash_ok=1,failheader;
static int erase37(unsigned a){assert(a>=FL_DATA_LO&&a!=0xaf000u&&a<FL_DATA_HI);memset(nor+a,255,4096);return 0;}
static int fl_write(unsigned a,const uint8_t *p,unsigned n){
    if(failheader&&n==32)return -1;
    for(unsigned i=0;i<n;i++){assert(nor[a+i]==255);nor[a+i]=p[i];}
    return 0;
}
static int st_read(unsigned a,void *p,unsigned n){memcpy(p,nor+a,n);return 0;}
#include "store.h"
static void boot(void){loaded=-1;scanned=0;}
static void tap(int b){h1_button(b,1);h1_button(b,0);}
static void menu(int scene,int save){
    h1_button(H1_BTN_HOME,1);tap(H1_BTN_SAVE);h1_button(H1_BTN_HOME,0);
    if(scene)h1_encoder(H1_ENC_K1,1);
    if(save)h1_encoder(H1_ENC_ALGO,1);
    h1_frame(1000);
    tap(H1_BTN_SAVE);
}
int main(void){
    memset(nor,255,sizeof nor);nor[FL_DATA_LO]=44;
    uint8_t data[640];
    for(int i=0;i<136;i++){
        memset(data,i,sizeof data);
        assert(store37(i,data,i<120?160:640,1)==1);
    }
    boot();
    for(int i=0;i<136;i++){
        int n=i<120?160:640;
        assert(store37(i,data,n,0)==1);
        for(int j=0;j<n;j++)assert(data[j]==i);
    }
    failheader=1;assert(store37(3,data,160,1)<0);boot();failheader=0;
    assert(store37(3,data,160,0)==1&&data[0]==3&&nor[FL_DATA_LO]==44);
    memset(nor,0,sizeof nor);boot();assert(store37(0,data,160,1)==-2);
    memset(nor,255,sizeof nor);boot();
    h1_init(44100);int32_t out[256];
    for(int i=0;i<2300;i++)h1_render(out,128);
    assert(h1_silent());
    int a=st.inst;KNOBS_NOW(a)[0]=83;menu(0,1);boot();
    KNOBS_NOW(a)[0]=28;menu(0,1);tap(H1_BTN_HOME);
    menu(0,0);assert(KNOBS_NOW(a)[0]==83);
    perf_mode=2;perf_inst[0]=3;perf_inst[1]=13;perf_focus=1;st.inst=13;
    st.keys[0]=5;st.keys[1]=2;st.rack[3][3][2]=71;st.rack[13][2][2]=64;
    menu(1,1);boot();st.keys[0]=0;st.rack[3][3][2]=0;st.rack[13][2][2]=0;
    perf_mode=0;perf_focus=0;st.inst=3;st.glo[0]=95;
    menu(1,0);h1_render(out,128);
    assert(eng_perf_mode()==2&&perf_focus==1&&st.inst==13&&st.keys[0]==5&&st.glo[0]==95);
    assert(st.rack[3][3][2]==71&&st.rack[13][2][2]==64);
    puts("136 slots, restart, foreign data, full flash, interrupted write, USER and SCENE recall PASS");
}

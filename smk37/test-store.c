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

extern void smk_note(int,int),smk_setup(void),smk_restore(void),smk_service(void);
extern int smk_pad_state(int);
static int32_t out[256];
static void run(int n){while(n--)h1_render(out,128);}
static void combo(int b){h1_button(H1_BTN_HOME,1);tap(b);h1_button(H1_BTN_HOME,0);run(2);}
static void hit(int i){smk_note(37+i,110);smk_note(37+i,0);run(3);}
static int gates(int inst){int n=0;for(int j=0;j<NVOICE;j++)n+=voices[j].stage&&voices[j].gate&&PART_INST(voices[j].part)==inst;return n;}
static void start(void){boot();h1_init(44100);smk_setup();smk_restore();run(2400);}
static int msg[3];
static void recv28(uint8_t s,uint8_t a,uint8_t b){msg[0]=s;msg[1]=a;msg[2]=b;}
static void verify28(void){
    start();h1_midi_out(recv28);
    combo(H1_BTN_SEL);assert(midi28);smk_note(12,99);assert(msg[0]==144&&msg[1]==60&&msg[2]==99);
    tap(H1_BTN_OCTUP);smk_note(12,0);assert(msg[0]==128&&msg[1]==60);
    h1_encoder(H1_ENC_K1,1);assert(msg[0]==176&&msg[1]==20);
    tap(H1_BTN_EDIT);hit(1);h1_encoder(H1_ENC_PRESET,1);h1_encoder(H1_ENC_K1,10);
    tap(H1_BTN_SAVE);tap(H1_BTN_HOME);assert(!midi28);
    start();h1_midi_out(recv28);combo(H1_BTN_SEL);smk_note(38,99);
    assert(msg[0]==176&&msg[1]==47&&msg[2]==127);smk_note(38,0);assert(!msg[2]);
    tap(H1_BTN_HOME);combo(H1_BTN_OCTUP);tap(H1_BTN_FX);
    h1_encoder(H1_ENC_K1,5);h1_encoder(H1_ENC_PRESET,48);
    assert(eq28[4]&&eq28[0]==17&&analog28==48);tap(H1_BTN_SAVE);tap(H1_BTN_HOME);
    start();assert(eq28[0]==17&&analog28==48);
    combo(H1_BTN_FX);smk_note(52,100);run(80);assert(live28==128&&fx28[7]>.99f);
    smk_note(52,0);run(80);assert(!live28&&fx28[7]<.001f);combo(H1_BTN_FX);
    smk_note(12,100);smk_note(16,100);smk_note(19,100);
    assert(!strcmp(h1_toast_now(),"C"));smk_note(12,0);smk_note(16,0);smk_note(19,0);run(2400);
    combo(H1_BTN_LFO);h1_encoder(H1_ENC_K1,15);tap(H1_BTN_SAVE);tap(H1_BTN_HOME);
    start();combo(H1_BTN_LFO);tap(H1_BTN_PLAY);run(4);assert(eng_perf_mode()==2&&st.keys[0]==5);
    tap(H1_BTN_HOME);start();
    combo(H1_BTN_ARP);
    int chord=perf_inst[0],solo=perf_inst[1];
    hit(8);hit(0);
    int keys[]={6,10,13};
    for(int j=0;j<3;j++)smk_note(keys[j],100);
    assert(!strcmp(h1_toast_now(),"F#  Gb"));
    for(int j=0;j<3;j++)smk_note(keys[j],0);
    run(2400);smk_service();
    smk_note(37,100);run(4);
    assert(!strcmp(h1_toast_now(),"F#  Gb")&&gates(chord)==3);
    for(int j=5;j<=11;j++){
        smk_note(j,90);run(2);assert(gates(chord)==3&&gates(solo)==1);
        smk_note(j,0);run(2);assert(!gates(solo));
    }
    smk_note(37,0);run(4);hit(15);assert(!eng_perf_mode());
    smk_note(6,100);smk_note(9,100);smk_note(14,100);
    assert(!strcmp(h1_toast_now(),"D/F#  D/Gb"));
    smk_note(6,0);smk_note(9,0);smk_note(14,0);
    puts("MIDI, EQ, FX, chord names, chromatic pads, setlist PASS");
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

    start();
    assert(h1_silent());
    int a=st.inst;KNOBS_NOW(a)[0]=83;
    combo(H1_BTN_SAVE);hit(2);tap(H1_BTN_SAVE);
    KNOBS_NOW(a)[0]=28;
    combo(H1_BTN_SAVE);hit(2);tap(H1_BTN_SAVE);tap(H1_BTN_HOME);
    start();
    int original=KNOBS_NOW(st.inst)[0];
    h1_encoder(H1_ENC_PRESET,-1);
    assert(KNOBS_NOW(a)[0]==83&&strstr(h1_toast_now(),"U3"));
    h1_encoder(H1_ENC_PRESET,1);assert(KNOBS_NOW(a)[0]==original);
    h1_encoder(H1_ENC_PRESET,-1);assert(KNOBS_NOW(a)[0]==83);
    h1_encoder(H1_ENC_PRESET,1);
    combo(H1_BTN_ARP);assert(eng_perf_mode()==PERF_CHORD);
    int ca=perf_inst[0],lead=perf_inst[1];
    hit(13);hit(8);hit(7);
    for(int j=0;j<5;j++)smk_note(j*3,100);
    run(3);assert(gates(ca)==5);
    for(int j=0;j<5;j++)smk_note(j*3,0);
    run(2400);smk_service();assert(smk_pad_state(7)==2);
    hit(8);hit(7);
    for(int j=0;j<6;j++)smk_note(10+j,90);
    for(int j=0;j<6;j++)smk_note(10+j,0);
    run(3);
    smk_note(44,90);smk_note(5,99);run(5);
    assert(gates(ca)==5&&gates(lead)==1);
    smk_note(44,0);run(4);assert(!gates(ca)&&gates(lead)==1);
    smk_note(5,0);hit(9);hit(7);assert(gates(ca)==5);hit(14);assert(!gates(ca));
    run(2400);
    st.keys[0]=5;st.keys[1]=2;st.rack[ca][3][2]=71;st.rack[lead][2][2]=64;
    combo(H1_BTN_PLAY);combo(H1_BTN_SAVE);hit(15);tap(H1_BTN_SAVE);
    assert(smk_pad_state(15)==6);
    combo(H1_BTN_PLAY);combo(H1_BTN_ARP);
    start();combo(H1_BTN_ARP);hit(13);assert(smk_pad_state(7)==2);
    st.glo[0]=95;combo(H1_BTN_PLAY);hit(15);
    assert(eng_perf_mode()==2&&st.keys[0]==5&&st.glo[0]==95);
    assert(st.rack[ca][3][2]==71&&st.rack[lead][2][2]==64);
    combo(H1_BTN_PLAY);hit(7);assert(gates(ca)==5);
    hit(14);assert(!gates(ca));
    verify28();
    puts("Direct USER, factory restore, 5 voices + lead, overflow, chord flash, SCENE 16, interrupted save PASS");
}

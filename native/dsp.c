#include "dsp.h"
#include "tables.h"
const char *const an_names[6]={"DUB SIREN","DEATH RAY","UFO SIGNAL","RADIO STATIC","COSMIC DROP","BLACK HOLE"};
const AnParams an_presets[6] = {
 {0,42,64,48,42,340,72,42,48},{12,34,88,66,57,210,66,45,48},
 {-12,64,78,42,48,380,82,46,48},{0,90,75,59,65,190,59,36,48},
 {7,21,74,52,34,290,75,47,48},{-24,6,56,33,76,640,90,58,48}};
static int32_t clip(int32_t x,int32_t lo,int32_t hi){return x<lo?lo:x>hi?hi:x;}
static int32_t qmul(int32_t x,int32_t y){return (x*y)>>15;}
static int32_t abs32(int32_t x){return x<0?-x:x;}
static int32_t sine(uint32_t p){return sin_table[p>>22];}
static int32_t tri(uint32_t p){int32_t x=(int32_t)(p>>16);return x<32768?2*x-32768:98302-2*x;}
static int32_t ramp(uint32_t p){return (int32_t)(p>>16)-32768;}
static int32_t square(uint32_t p,uint32_t w){return p<w?28000:-28000;}
static int32_t soft(int32_t x){int32_t a=abs32(x),v=a<16384?a:16384+((a-16384)>>2);v=clip(v,0,30000);return x<0?-v:v;}
static int32_t randq(AnDSP *d){uint32_t r=d->rng;r^=r<<13;r^=r>>17;r^=r<<5;d->rng=r;return (int32_t)(r>>16)-32768;}
static uint32_t step_for(int semitone){
    uint32_t r=ratio_q16[clip(semitone,-96,96)+96];
    /* 220 Hz oscillator, 0.19 Fs ceiling. 64-bit multiply only at control rate. */
    uint64_t v=((uint64_t)21426120u*r)>>16;return v>816043786u?816043786u:(uint32_t)v;
}
void an_init(AnDSP*d){
    unsigned char *x=(unsigned char*)d;for(uint32_t i=0;i<sizeof(*d);i++)x[i]=0;
    d->p=an_presets[0];d->tape=1;d->rng=0x132b7ad5u;d->delay_q8=(AN_RATE*340u*256u)/1000u;
    d->velocity=32767;d->one_amp=32767;d->subtick=31;
}
void an_trigger(AnDSP*d,int engine,int velocity){
    if(engine<0||engine>=6)return;
    d->engine=(uint8_t)engine;d->gate=1;d->active=1;d->env=0;
    d->phase=d->phase2=d->lfo=d->age=0;d->one_amp=32767;d->hold=randq(d);
    d->pitch_env=engine==1?18:engine==4?29:0;d->velocity=clip(velocity,1,127)*258;
    d->hold_type=engine!=1&&engine!=4;d->subtick=31;d->lp1=d->lp2=0;
}
void an_release(AnDSP*d){d->gate=0;}
void an_panic(AnDSP*d){
    d->gate=d->active=0;d->env=d->level=d->tape_lp=d->tape_dc=d->lp1=d->lp2=0;
    for(uint32_t i=0;i<AN_DELAY_LEN;i++)d->delay[i]=0;
}
static void control(AnDSP*d){
    AnParams*p=&d->p;uint16_t m=d->mods;int depth=clip(p->depth,0,100),ch=clip(p->character,0,100),color=clip(p->color,0,100);
    int motion=clip(p->motion,1,300);if(m&AN_FAST)motion*=2;if(m&AN_SLOW)motion=(motion+1)/2;if(m&AN_CHAOS)motion+=motion/2;motion=clip(motion,1,600);
    uint32_t old=d->lfo;
    d->lfo+=(uint32_t)((uint64_t)motion*311652u); /* 32 samples / 44100 s, rate in 0.1 Hz */
    if(d->lfo<old)d->hold=randq(d);
    d->wow+=1777000u;d->flutter+=30200000u;
    int32_t l=sine(d->lfo),t=tri(d->lfo),step=d->lfo<0x80000000u?32767:-32767;
    int pitch=clip(p->pitch,-48,48)+(m&AN_PITCH_UP?12:0)-(m&AN_PITCH_DOWN?12:0);
    if(m&AN_CHAOS)pitch+=(d->hold*5)>>15;
    if(m&AN_SH)pitch+=(d->hold*depth*18/100)>>15;
    int32_t ratio=65536;
    switch(d->engine){
    case 0:pitch+=((step*(100-ch)+t*ch)/100*depth*15/100)>>15;ratio=131072;break;
    case 1:{int32_t target=18-depth*55/100;int duration=clip(390-motion,80,360);d->pitch_env=target+(18-target)*clip(duration-(int)d->age,0,duration)/duration;pitch+=d->pitch_env;ratio=183501;break;}
    case 2:pitch+=(l*depth*16/100)>>15;ratio=65930+ch*38;break;
    case 3:pitch+=(d->hold*depth*28/100)>>15;ratio=209715;break;
    case 4:{int32_t target=29-depth*52/100;int duration=clip(110-motion/2,22,105);d->pitch_env=target+(29-target)*clip(duration-(int)d->age,0,duration)/duration;pitch+=d->pitch_env;ratio=98304;break;}
    case 5:pitch-=10;pitch+=(l*depth*7/100)>>15;ratio=98304+ch*805;break;
    }
    if(m&AN_STOP){pitch-=clip((int)d->age/15,0,36);}
    uint32_t target_inc=step_for(pitch);d->inc=target_inc;uint64_t a=((uint64_t)target_inc*(uint32_t)ratio)>>16;d->inc2=a>1073741824u?1073741824u:(uint32_t)a;
    d->shape=ch*327;d->amp=(d->engine==2||d->engine==5)?25000+(l>>3):32767;
    d->drive=32768+ch*430+(m&AN_DRIVE?30000:0); /* used via shifted 64-bit product only in DSP */
    /* stable two one-pole stages; resonant feedback bounded, noise gets band-pass. */
    d->filter_k=clip(600+color*245+(l*depth/100>>5),500,27000);
    d->resonance=ch*100;
    d->mix_q15=clip(p->mix+(m&AN_THROW?22:0),0,95)*327;
    d->fb_q15=clip(p->feedback+(m&AN_THROW?17:0),0,108)*327;
    if(m&AN_FREEZE)d->fb_q15=32767;
    d->output_gain=clip(p->master,0,100)*230;
    d->mod_delay=(sine(d->wow)*65+sine(d->flutter)*12)>>15;
    if(d->engine==1||d->engine==4){int shift=d->engine==1?8:7;d->one_amp-=1+(d->one_amp>>shift);if(d->one_amp<=0){d->one_amp=0;d->active=0;d->env=0;}}
    d->age++;
}
int16_t an_sample(AnDSP*d){
    if(++d->subtick>=32){d->subtick=0;control(d);}
    int32_t dry=0;
    if(d->active){
        int target=(d->hold_type&&!d->gate)?0:32767;
        if(target){d->env+=(32767-d->env)/64+1;d->env=clip(d->env,0,32767);}
        else{d->env-=1+(d->env>>10);if(d->env<=0){d->env=0;d->active=0;}}
        d->phase+=d->inc;d->phase2+=d->inc2;
        int32_t a=sine(d->phase),b=sine(d->phase2),x=0;
        int32_t n=randq(d),ch=d->shape;
        uint32_t width=0x80000000u+(uint32_t)(sine(d->lfo)*ch);
        switch(d->engine){
        case 0:x=square(d->phase,width);x+=(qmul(a-x,ch)>>1);break;
        case 1:x=a+qmul(ramp(d->phase)-a,ch);x=(x*3+sine(d->phase+(uint32_t)(qmul(b,ch)*32768)))/4;break;
        case 2:x=(a+b)/2;x+=qmul(sine(d->phase+(uint32_t)(qmul(b,ch)*65536))-x,ch);break;
        case 3:x=qmul(n,20000+(sine(d->lfo)>>2))+(a>>3)+(square(d->phase,0x80000000u)>>4);break;
        case 4:x=sine(d->phase+(uint32_t)(qmul(b,ch)*65536));x=(x*7+n)/8;break;
        case 5:x=(a*2+b)/3;x+=qmul(qmul(a,b)-x,ch);x+=qmul(n,ch)>>4;break;
        }
        if(d->mods&AN_RING)x=qmul(x,b);
        x=clip(x,-32767,32767);
        x-=qmul(d->lp1-d->lp2,d->resonance);
        d->lp1+=qmul(clip(x-d->lp1,-65535,65535),d->filter_k);
        d->lp1=clip(d->lp1,-32767,32767);
        d->lp2+=qmul(d->lp1-d->lp2,d->filter_k);
        d->lp2=clip(d->lp2,-32767,32767);
        x=d->engine==3?clip((d->lp1-d->lp2)*2,-32767,32767):d->lp2;
        x=soft((x*(d->drive>>2))>>13);
        x=qmul(qmul(qmul(x,d->env),d->one_amp),d->velocity);
        dry=qmul(x,d->amp);
    }
    /* Fractional tape read head, no floating point. 1s maximum. */
    uint32_t ms=(uint32_t)clip(d->p.time,35,AN_DELAY_MAX_MS);
    if(d->mods&AN_STOP)ms=AN_DELAY_MAX_MS;
    uint32_t goal=(ms*11289u);
    int32_t diff=(int32_t)goal-(int32_t)d->delay_q8;
    int32_t move=diff/2048;if(!move&&diff)move=diff>0?1:-1;
    d->delay_q8=(uint32_t)((int32_t)d->delay_q8+move);
    int32_t delay=clip((int32_t)d->delay_q8+(d->mod_delay*256),512,(AN_DELAY_LEN-3)*256);
    int32_t ri=(int32_t)d->write-(delay>>8);if(ri<0)ri+=AN_DELAY_LEN;
    uint32_t next=ri?(uint32_t)(ri-1):AN_DELAY_LEN-1;int32_t wet=d->delay[ri]+(((int32_t)d->delay[next]-d->delay[ri])*(delay&255)>>8);
    d->tape_lp+=(wet-d->tape_lp)>>3;d->tape_dc+=(d->tape_lp-d->tape_dc)>>9;
    int32_t record=0;
    if(d->tape){
        int32_t loop=d->tape_lp-d->tape_dc;
        record=(d->mods&AN_FREEZE)?wet:soft((dry*3>>2)+qmul(clip(loop,-32767,32767),d->fb_q15));
    }
    d->delay[d->write]=(int16_t)record;if(++d->write>=AN_DELAY_LEN)d->write=0;
    int32_t mix=d->tape?d->mix_q15:0;
    int32_t result=qmul(soft(qmul(dry,32767-(mix>>2))+qmul(wet,mix)),d->output_gain);
    if(abs32(result)>d->level)d->level=abs32(result);else if(d->level>0)d->level-=1+(d->level>>10);
    return (int16_t)clip(result,-24500,24500);
}
void an_audio(AnDSP*d,int16_t*stereo,uint32_t frames){
    for(uint32_t i=0;i<frames;i++){int16_t x=an_sample(d);stereo[i*2]=x;stereo[i*2+1]=x;}
}

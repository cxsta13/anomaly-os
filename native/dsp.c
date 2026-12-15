#include "dsp.h"
#include "tables.h"
#include "waves.h"
#include "presets.h"
const char *const an_pages[AN_PAGE_COUNT]={"PERFORM","OSC","ADSR","LFO 1","LFO 2","ECHO","TAPE","REVERB","DIRT","CLOCK","FILTER","MOD ENV","MATRIX 1","MATRIX 2","INSERT","ARP","ARP ADV","SYSTEM","PERF FX","FAVORITES","SAVE AS","OSC 2","VOICE","RISE/FALL SYNC","COLOR","MOTION","DECAY","FX RACK"};
const char *const an_divisions[AN_DIV_COUNT]={"FREE","1/16","1/8","1/8 D","1/4","1/4 D","1/2","1/4 T","1/32","1/8 T","1 BAR","2 BARS","4 BARS","8 BARS"};
const char *const an_shapes[10]={"SINE","TRI","RAMP","SQUARE","S&H","RANDOM","BERNOULLI","CHAOS","EXP","BURST"};
const char *const an_routes[8]={"PITCH","RATE","TONE","AMP","MORPH","FEEDBACK","REVERB","INSERT"};
const char *const an_verbs[4]={"OFF","SPRING","PLATE","HALL"};
const char *const an_inserts[13]={"OFF","RING","FREQ SHIFT","CRUSH","REDUCER","COMB","RESONATE","REVERSE","PHASER","STUTTER","SHIMMER","SWEEP","CHAOS"};
const char *const an_perfnames[14]={"PITCH +","PITCH -","RATE X2","RATE /2","RING","S&H","DIRT","ECHO THROW","FREEZE","CHAOS","TAPE STOP","VERB THROW","REVERSE","STUTTER"};
const uint16_t an_perfmasks[14]={AN_PITCH_UP,AN_PITCH_DOWN,AN_FAST,AN_SLOW,AN_RING,AN_SH,AN_DRIVE,AN_THROW,AN_FREEZE,AN_CHAOS,AN_STOP,AN_VERB_THROW,AN_REVERSE,AN_STUTTER};
const char *const an_arpnames[6]={"UP","DOWN","UP/DOWN","RANDOM","AS PLAYED","TURING"};
static int32_t clip(int32_t x,int32_t lo,int32_t hi){return x<lo?lo:x>hi?hi:x;}
static int32_t qmul(int32_t a,int32_t b){return (a*b)>>15;}
static int32_t soft(int32_t x){int32_t a=x<0?-x:x;if(a>16384)a=16384+(a-16384)/4;a=clip(a,0,30000);return x<0?-a:a;}
static int32_t sine(uint32_t p){uint32_t i=p>>22;return sin_table[i]+(((int32_t)sin_table[(i+1)&1023]-sin_table[i])*(int32_t)((p>>14)&255)>>8);}
static int32_t tri(uint32_t p){int32_t x=p>>16;return x<32768?2*x-32768:98302-2*x;}
static int32_t rnd(AnDSP*d){uint32_t r=d->rng;r^=r<<13;r^=r>>17;r^=r<<5;d->rng=r;return (int32_t)(r>>16)-32768;}
static int32_t lerp(int32_t a,int32_t b,int32_t frac){return a+(((b-a)*frac)>>8);}
static int32_t read_wave(int wave,int mip,uint32_t p){
 uint32_t i=p>>25;const int16_t*t=waves[wave][mip];return lerp(t[i],t[(i+1)&127],(p>>17)&255);
}
static int mip_for(uint32_t inc){return inc<65000000u?0:inc<130000000u?1:inc<260000000u?2:3;}
static int32_t wave_at(int morph,uint32_t phase,uint32_t inc){
 int w=clip(morph,0,1024);int i=w>>8,m=mip_for(inc);int32_t a=read_wave(i,m,phase);
 return i==4?a:lerp(a,read_wave(i+1,m,phase),w&255);
}
static uint32_t hz_inc(int hz,int cents){
 /* Interpolate the ratio LUT between adjacent semitones, never quantize pitch. */
 int c=clip(cents,-7200,7200)+9600,i=c/100,f=c%100;
 uint32_t a=ratio_q16[i],b=ratio_q16[i+1],r=a+(b-a)*(uint32_t)f/100u;
 uint64_t step=((uint64_t)hz*97392u*r)>>16;
 return step>750000000u?750000000u:(uint32_t)step;
}
static const uint8_t div_num[AN_DIV_COUNT]={1,1,1,3,1,3,2,2,1,1,4,8,16,32},div_den[AN_DIV_COUNT]={1,4,2,4,1,2,1,3,8,3,1,1,1,1};
int an_family(int p){return p<18?p/6:3;}
int an_first(int f){return f*6;}
int an_count(int f){return f==3?18:6;}
int an_duration_ms(const AnDSP*d,int ms,int sync){int s=clip(sync,0,AN_DIV_COUNT-1);return s?60000*div_num[s]/(clip(d->bpm,40,240)*div_den[s]):ms;}
int an_delay_ms(const AnDSP*d){
 return clip(an_duration_ms(d,d->p.time,d->p.echo_sync),25,AN_DELAY_MAX_MS);
}
static uint32_t rate_inc(int rate,int sync,int bpm){
 if(sync){return (uint32_t)(((uint64_t)bpm*div_den[sync]*4294967296ULL)/(60u*2756u*div_num[sync]));}
 return (uint32_t)clip(rate,1,600)*155826u;
}
void an_sanitize(AnParams*p){
#define C(n,a,b) p->n=(int16_t)clip(p->n,a,b)
 C(pitch,40,3500);C(motion,1,300);C(depth,0,100);C(color,0,100);C(character,5,95);C(wave,0,100);C(blend,0,100);C(ratio,25,400);
 C(attack,2,2000);C(decay,5,3000);C(sustain,0,100);C(release,5,3000);C(oneshot,0,1);
 C(shape,0,9);C(route,0,7);C(sync,0,AN_DIV_COUNT-1);C(lfo2rate,1,300);C(lfo2depth,0,100);C(lfo2shape,0,9);C(lfo2route,0,7);C(lfo2sync,0,AN_DIV_COUNT-1);
 C(time,25,AN_DELAY_MAX_MS);C(feedback,0,105);C(mix,0,100);C(echo_sync,0,9);C(heads,1,3);C(wear,0,100);C(wow_amt,0,100);C(flutter_amt,0,100);
 C(verb,0,3);C(verbmix,0,100);C(verbdecay,0,100);C(verbtone,0,100);C(drive,0,100);C(noise,0,100);
 C(filter,0,3);C(resonance,0,95);C(envattack,2,2000);C(envdecay,5,3000);C(envsustain,0,100);C(envrelease,5,3000);C(envamt,-100,100);C(sub,0,100);C(glide,0,100);
 C(insert,0,12);C(insertamt,0,100);C(mod1src,0,4);C(mod2src,0,4);C(mod1dst,0,7);C(mod2dst,0,7);C(mod1amt,-100,100);C(mod2amt,-100,100);
 C(arpmode,0,5);C(arpdiv,0,4);C(arpgate,5,100);C(arpswing,0,48);C(arpoct,1,4);C(arpprob,0,100);C(arpratchet,1,4);C(perf1,0,13);C(perf2,0,13);C(perf3,0,13);C(perf4,0,13);
 C(rise,20,12000);C(fall,20,12000);C(impact,0,100);C(texture,0,100);C(rise_sync,0,AN_DIV_COUNT-1);C(fall_sync,0,AN_DIV_COUNT-1);
 C(wave2,0,100);C(osc2oct,-2,2);C(detune,-50,50);C(voicing,0,2);C(voice_mode,0,2);C(drift,0,100);C(fm,0,100);C(pwm_amt,0,100);
 C(colorfx,0,5);C(coloramt,0,100);C(motionfx,0,6);C(motionamt,0,100);C(motionrate,1,300);C(motionsync,0,AN_DIV_COUNT-1);C(decayfx,0,5);C(decayamt,0,100);C(echo_type,0,4);C(fxorder,0,2);
#undef C
}
void an_init(AnDSP*d){
 unsigned char*x=(unsigned char*)d;for(uint32_t i=0;i<sizeof(*d);i++)x[i]=0;
 d->p=an_presets[0];d->bpm=90;d->master=55;d->tape=1;d->rng=0x132b7ad5;d->delay_q8=320u*5645u;d->subtick=15;d->note=57;
}
void an_select(AnDSP*d,int engine){if(engine<0||engine>=AN_ENGINE_COUNT)return;an_panic(d);d->engine=(uint8_t)engine;d->p=an_presets[engine];}
/* Piecewise linear ADSR with sample-level ramp, retrigger from present level. */
static void segment(AnDSP*d,int stage,int goal,int ms){
 d->stage=(uint8_t)stage;d->env_goal=goal*65536;d->env_left=(uint32_t)clip(ms,2,3000)*AN_RATE/1000;
 d->env_step=(d->env_goal-d->env_q16)/(int32_t)d->env_left;
}
static void voice_segment(AnVoice*v,int stage,int goal,int ms){
 v->stage=(uint8_t)stage;v->goal=goal*65536;v->left=(uint32_t)clip(ms,2,3000)*AN_RATE/1000;v->step=(v->goal-v->env)/(int32_t)v->left;
}
static void voice_on(AnDSP*d,int note,int vel){
 int count=d->p.voice_mode?1:AN_VOICES,idx=0;
 for(int j=0;j<count;j++){if(d->voices[j].stage&&d->voices[j].note==note){idx=j;break;}if(!d->voices[j].stage){idx=j;break;}if(d->voices[j].age<d->voices[idx].age)idx=j;}
 AnVoice*v=&d->voices[idx];int legato=d->p.voice_mode==2&&v->gate;
 v->note=(uint8_t)clip(note,0,127);v->velocity=(uint8_t)clip(vel,1,127);v->gate=1;v->age=++d->voice_clock;
 if(!legato){v->filter_stage=1;if(!v->stage)v->inc=v->inc2=0;voice_segment(v,1,32767,d->p.attack);}
 d->active=d->gate=1;d->note=v->note;d->velocity=v->velocity*258;d->modstage=1;d->subtick=15;
}
void an_note_on(AnDSP*d,int note,int vel){d->note=(int16_t)clip(note,0,127);if(d->engine>=AN_CHROMA)voice_on(d,note,vel);else an_trigger(d,d->engine,vel);}
void an_note_off(AnDSP*d,int note){
 if(d->engine<AN_CHROMA){if(note==d->note)an_release(d);return;}
 for(int i=0;i<AN_VOICES;i++){AnVoice*v=&d->voices[i];if(v->stage&&v->gate&&v->note==note){v->gate=0;voice_segment(v,4,0,d->p.release);}}
 d->gate=0;for(int i=0;i<AN_VOICES;i++)d->gate|=d->voices[i].gate;
 if(!d->gate)d->modstage=3;
}
void an_all_off(AnDSP*d){an_release(d);}
void an_trigger(AnDSP*d,int engine,int velocity){
 if(engine<0||engine>=AN_ENGINE_COUNT)return;
 if(d->engine!=engine)an_select(d,engine);
 if(engine>=AN_CHROMA){voice_on(d,d->note,velocity);return;}
 if(engine>=AN_SURGE){d->surge_stage=1;d->surge_pos=0;d->surge_release=0;d->surge_energy=0;d->surge_hit=0;d->surge_rise_samples=(uint32_t)an_duration_ms(d,d->p.rise,d->p.rise_sync)*AN_RATE/1000;d->surge_start=0;}
 d->gate=d->active=1;d->age=0;d->modenv_age=0;d->modstage=1;d->velocity=clip(velocity,1,127)*258;d->subtick=15;
 if(d->p.oneshot){d->lfo=0;d->lfo2=0;}
 segment(d,1,32767,d->p.attack);
}
void an_release(AnDSP*d){
 d->gate=0;d->modstage=3;
 if(d->engine>=AN_CHROMA){for(int i=0;i<AN_VOICES;i++)if(d->voices[i].gate){d->voices[i].gate=0;voice_segment(&d->voices[i],4,0,d->p.release);}return;}
 if(d->engine>=AN_SURGE){if(d->surge_stage==1){d->surge_stage=2;d->surge_release=0;d->surge_start=d->surge_energy;d->surge_fall_samples=(uint32_t)an_duration_ms(d,d->p.fall,d->p.fall_sync)*AN_RATE/1000;d->surge_hit=32767;}return;}
 if(d->active&&!d->p.oneshot)segment(d,4,0,d->p.release);
}
void an_panic(AnDSP*d){
 d->gate=d->active=d->stage=0;d->env=d->env_q16=d->level=d->tape_lp=d->tape_dc=d->lp1=d->lp2=d->wet=d->wet_previous=d->rev_wet=d->rev_previous=d->previous_dry=0;d->env_left=0;
 for(uint32_t i=0;i<AN_DELAY_LEN;i++)d->delay[i]=0;
 for(uint32_t i=0;i<AN_REV_LEN;i++)d->rev[i]=0;
 for(int i=0;i<4;i++){d->rev_lp[i]=0;d->allpass[i]=0;}
 for(int i=0;i<AN_INSERT_LEN;i++)d->insertbuf[i]=0;
 d->rev_side=d->rev_side_previous=d->stereo_side=d->filter2a=d->filter2b=d->insert_hold=d->insert_lp=d->modenv=0;
 d->modstage=0;d->anomaly=d->anomaly_target=0;d->surge_stage=0;d->surge_energy=0;d->chorus_side=0;d->decay_lp=d->decay_dc=d->squash_env=0;
 unsigned char *v=(unsigned char*)d->voices;for(unsigned i=0;i<sizeof(d->voices);i++)v[i]=0;
}
static int32_t lfo_value(int shape,uint32_t ph,int32_t hold,int32_t smooth){
 switch(shape){case AN_TRI:return tri(ph);case AN_RAMP:return (int32_t)(ph>>16)-32768;case AN_SQUARE:return ph<0x80000000u?32767:-32767;case AN_HOLD:return hold;case AN_RANDOM:return smooth;case AN_BERNOULLI:return hold>0?32767:-32767;case AN_CHAOTIC:return (smooth+tri(ph*3u))/2;case AN_EXP:{int z=(int)(ph>>17);return 32767-(int)(((uint32_t)z*z)>>14);}case AN_BURST:return qmul(sine(ph*5u),32767-(int)(ph>>17));default:return sine(ph);}
}
static void route_mod(int route,int32_t val,int depth,int32_t*cents,int32_t*tone,int32_t*amp,int32_t*morph,int32_t*fb,int32_t*verb,int32_t*insert){
 int v=val*depth/100;
 switch(route){case AN_PITCH:*cents+=v*3600/32768;break;case AN_TONE:*tone+=v*42/32768;break;case AN_AMP:*amp-=v<0?-v/2:v/2;break;case AN_MORPH:*morph+=v/64;break;case AN_FEEDBACK:*fb+=v*50/32768;break;case AN_REVMIX:*verb+=v*50/32768;break;case AN_INSERT_AMT:*insert+=v*50/32768;break;default:break;}
}
static int mod_src(AnDSP*d,int src,int l,int l2){switch(src){case 0:return l;case 1:return l2;case 2:return d->modenv;case 3:return d->velocity;default:return d->pressure*258;}}
static void modenv(AnDSP*d){
 const AnParams*p=&d->p;
 int target=0,ms=p->envrelease;
 if(d->modstage==1){target=32767;ms=p->envattack;}
 else if(d->modstage==2){target=p->envsustain*32767/100;ms=p->envdecay;}
 int step=32767/clip(ms*AN_RATE/16000,1,10000);if(step<1)step=1;
 if(d->modenv<target){d->modenv+=step;if(d->modenv>=target){d->modenv=target;if(d->modstage==1)d->modstage=2;}}
 else if(d->modenv>target){d->modenv-=step;if(d->modenv<target)d->modenv=target;}
}
static void control(AnDSP*d){
 const AnParams*p=&d->p;uint16_t m=d->mods;uint32_t old=d->lfo2;int family=d->engine/6,k=d->engine%6;
 int ad=d->anomaly_target-d->anomaly;d->anomaly+=(int16_t)(ad/80+(ad>0&&ad<80)-(ad<0&&ad>-80));int chaos=d->anomaly/328;
 modenv(d);

 uint32_t r2=rate_inc(p->lfo2rate,p->lfo2sync,d->bpm);
 if(p->route==AN_RATE_MOD){int l1=lfo_value(p->shape,d->lfo,d->hold,d->rand_smooth);r2=(uint32_t)(((uint64_t)r2*(uint32_t)clip(256+l1*p->depth/16384,32,512))>>8);}
 d->lfo2+=r2;if(d->lfo2<old)d->hold2=rnd(d);
 d->rand_smooth2+=(d->hold2-d->rand_smooth2)/32;
 int32_t l2=lfo_value(p->lfo2shape,d->lfo2,d->hold2,d->rand_smooth2);
 uint32_t rate=rate_inc(p->motion,p->sync,d->bpm);
 /* LFO2 rate routing modulates physical phase velocity instead of changing notes. */
 if(p->lfo2route==AN_RATE_MOD){int f=256+l2*p->lfo2depth/16384;rate=(uint32_t)(((uint64_t)rate*(uint32_t)clip(f,32,512))>>8);}
 rate=(uint32_t)(((uint64_t)rate*(uint32_t)(256+chaos*4))>>8);
 if(p->mod1dst==AN_RATE_MOD)rate=(uint32_t)(((uint64_t)rate*(uint32_t)clip(256+mod_src(d,p->mod1src,tri(d->lfo),l2)*p->mod1amt/16384,32,512))>>8);
 if(p->mod2dst==AN_RATE_MOD)rate=(uint32_t)(((uint64_t)rate*(uint32_t)clip(256+mod_src(d,p->mod2src,tri(d->lfo),l2)*p->mod2amt/16384,32,512))>>8);
 if(m&AN_FAST)rate*=2;
 if(m&AN_SLOW)rate/=2;
 if(m&AN_CHAOS)rate=(uint32_t)(((uint64_t)rate*(uint32_t)(256+d->hold2/256))>>8);
 old=d->lfo;d->lfo+=rate;if(d->lfo<old)d->hold=rnd(d);
 d->rand_smooth+=(d->hold-d->rand_smooth)/24;
 int32_t l=lfo_value((m&AN_SH)?AN_HOLD:p->shape,d->lfo,d->hold,d->rand_smooth);
 /* Dedicated Dub modes: asymmetrical charge/discharge, pulse duty cycling,
    abrupt high/low (Classic) and free Hz drift. No keyboard quantization. */
 if(d->engine<6){
  if(d->engine==1&&p->shape==AN_TRI){uint32_t t=d->lfo>>16;int32_t z=t<46000?(int32_t)(t*65534u/46000u)-32767:32767-(int32_t)((t-46000)*65534u/19536u);l=z+(32767- (z*z>>15))/5;}
  if(d->engine==3&&p->shape==AN_RAMP){int32_t z=(int32_t)(d->lfo>>17);l=32767-(int32_t)(((uint32_t)z*z)>>14);}
 }
 int32_t cents=0,tone=p->color,amp=32767,morph=p->wave*1024/100,fb=p->feedback,verb=p->verbmix,ins=p->insertamt;
 route_mod(p->route,l,p->depth,&cents,&tone,&amp,&morph,&fb,&verb,&ins);
 if(d->engine<6&&p->route==AN_PITCH)cents=(cents*(d->engine==0?40:55))/100;
 route_mod(p->lfo2route,l2,p->lfo2depth,&cents,&tone,&amp,&morph,&fb,&verb,&ins);
 if(d->engine<6)cents+=sine(d->wow)/1024+d->rand_smooth2/1024;
 route_mod(p->mod1dst,mod_src(d,p->mod1src,l,l2),p->mod1amt,&cents,&tone,&amp,&morph,&fb,&verb,&ins);
 route_mod(p->mod2dst,mod_src(d,p->mod2src,l,l2),p->mod2amt,&cents,&tone,&amp,&morph,&fb,&verb,&ins);
 if(family<3)tone+=d->modenv*p->envamt/65536;
 if(family==1&&(k==0||k==2||k==4)){int duration=clip(p->decay*AN_RATE/16000,1,10000);int sweep=k==3||k==4?-1:1;cents+=sweep*(2400-4800*clip(d->age,0,duration)/duration);}
 if(family<2)cents+=((int)d->note-57)*100;
 if(family==2){int energy=d->surge_energy;cents+=((int)d->note-57)*45+energy*3600/32768;if(d->surge_stage==2)cents-=1800*(32767-energy)/32768;tone=clip(12+energy*p->color/32768,2,100);}
 if(family>=3){cents=cents/12;d->synth_cents=cents+d->rand_smooth2*p->drift/65536;d->synth_tone=tone;}
 cents+=d->rand_smooth2*p->drift/65536;

 cents+=chaos*d->rand_smooth2/1024; morph+=chaos*l2/4096;fb+=chaos/2;verb+=chaos/3;ins+=chaos/2;
 if(m&AN_PITCH_UP)cents+=1200;
 if(m&AN_PITCH_DOWN)cents-=1200;
 if(m&AN_STOP)cents-=clip(d->age*4,0,3600);
 if(family>=3){
  for(int j=0;j<AN_VOICES;j++){AnVoice*v=&d->voices[j];if(!v->stage)continue;
   int c=d->synth_cents+((int)v->note-57)*100;v->target=hz_inc(p->pitch,c);
   uint64_t t=(uint64_t)hz_inc(p->pitch,c+p->detune+p->osc2oct*1200)*p->ratio/100u;v->target2=t>750000000u?750000000u:(uint32_t)t;
   if(!v->inc)v->inc=v->target;
   if(!v->inc2)v->inc2=v->target2;
  }
 }
 d->motion_phase+=rate_inc(p->motionrate,p->motionsync,d->bpm);
 d->target_inc=hz_inc(p->pitch,cents);uint64_t b=(uint64_t)d->target_inc*p->ratio/100;d->target_inc2=b>750000000u?750000000u:(uint32_t)b;
 if(!d->inc){d->inc=d->target_inc;d->inc2=d->target_inc2;}
 d->tone=clip(tone,0,100);d->amp=clip(amp,0,32767);d->morph=clip(morph,0,1024);
 d->pwm=clip(p->character*655/1+(d->engine==2?l/3:0),4500,61000);
 if(d->engine==2)d->amp=qmul(d->amp,l>0?32767:4500);
 d->filter_k=clip(1800+d->tone*275,1200,29500);
 d->drive=32768+p->drive*430+chaos*180+(m&AN_DRIVE?25000:0);d->mix_q15=clip(p->mix+(m&AN_THROW?35:0),0,100)*327;
 d->fb_q15=clip(fb+(m&AN_THROW?12:0),0,105)*327;if(m&AN_FREEZE)d->fb_q15=32767;
 d->output_gain=clip(d->master,0,100)*260;
 d->verb_amount=clip(verb+(m&AN_VERB_THROW?50:0),0,100)*300;d->insert_amount=clip(ins,0,100);
 d->wow+=936000u;d->flutter+=15100000u;
 d->mod_delay=(sine(d->wow)*p->wow_amt/100+sine(d->flutter)*p->flutter_amt/600)*18/32768;
 if(d->age<1000000)d->age++;
 d->delay_goal=(uint32_t)((m&AN_STOP)?AN_DELAY_MAX_MS:an_delay_ms(d))*5645u;
}
/* FX at half rate: filtered input, 1.48 s delay with three head positions.
   Small shared reverberator: two dispersion/diffusion allpasses, four damped combs.
   Different line lengths, damping and diffusion for each mode; not convolution. */
static int32_t tape_read(const AnDSP*d,int32_t delay){
 delay=clip(delay,512,(AN_DELAY_LEN-3)*256);uint32_t i=(d->write-(uint32_t)(delay>>8))&(AN_DELAY_LEN-1);
 return lerp(d->delay[i],d->delay[(i-1)&(AN_DELAY_LEN-1)],delay&255);
}
static const uint16_t offsets[6]={0,3000,5600,7900,9900,11000};
static const uint16_t lengths[3][6]={{1163,1487,1867,1931,271,499},{1117,1423,1699,1877,137,317},{2311,2591,2179,1973,431,809}};
static int32_t reverb(AnDSP*d,int32_t input){
 int type=d->p.verb;d->rev_side_previous=d->rev_side;d->rev_side=0;if(!type)return 0;
 const uint16_t*len=lengths[type-1];int32_t x=input;
 for(int j=4;j<6;j++){uint16_t i=offsets[j]+d->rev_pos[j];int v=d->rev[i];int g=type==1?(j==4?24576:-21299):16384;int y=v-qmul(x,g);d->rev[i]=(int16_t)clip(x+qmul(y,g),-30000,30000);if(++d->rev_pos[j]>=len[j])d->rev_pos[j]=0;x=clip(y,-30000,30000);}
 int32_t sum=0;int fb=17400+d->p.verbdecay*144;int damp=2200+d->p.verbtone*135;if(type==1)damp+=2600;
 for(int j=0;j<4;j++){uint16_t i=offsets[j]+d->rev_pos[j];int v=d->rev[i];d->rev_lp[j]+=qmul(v-d->rev_lp[j],damp);int loop=type==1&&j%2?-d->rev_lp[j]:d->rev_lp[j];d->rev[i]=(int16_t)soft(x/3+qmul(loop,fb));if(++d->rev_pos[j]>=len[j])d->rev_pos[j]=0;sum+=v;d->rev_side+=(j%2?-v:v)/5;}
 return sum/3;
}
static void fx(AnDSP*d,int dry){
 /* Fractional read target, calculated at control rate. */
 uint32_t goal=d->delay_goal;int diff=(int)goal-(int)d->delay_q8;int step=diff/720;if(!step&&diff)step=diff>0?1:-1;d->delay_q8=(uint32_t)((int)d->delay_q8+step);
 int offset=clip((int)d->delay_q8+d->mod_delay*256,512,(AN_DELAY_LEN-3)*256);
 int32_t wet=tape_read(d,offset);
 if(d->p.echo_type==3){uint32_t span=(uint32_t)clip(offset>>8,128,15000);uint32_t p=(d->reverse_pos+1)%span,q=(p+span/2)%span;d->reverse_pos=p;int win=(int)(p<span/2?p:span-p)*512/(int)span;wet=lerp(tape_read(d,(int)(span+2*q)*256),tape_read(d,(int)(span+2*p)*256),win);}
 if(d->p.echo_type==4){uint32_t span=(uint32_t)clip(offset>>8,128,8192);uint32_t t=(d->write/((span/4)+1))&3;wet=tape_read(d,offset/(int)(1+t));}
 if(d->p.insert==7||d->mods&AN_REVERSE){uint32_t span=(uint32_t)clip(offset>>8,64,16000);d->reverse_pos=(d->reverse_pos+1)%span;int r=clip((int)(span+d->reverse_pos*2)*256,512,(AN_DELAY_LEN-3)*256);wet=lerp(wet,tape_read(d,r),d->mods&AN_REVERSE?256:d->insert_amount*256/100);}
 if(d->p.echo_type==1&&d->p.heads>=2)wet=(wet*2+tape_read(d,offset*2/3))/3;
 if(d->p.echo_type==1&&d->p.heads>=3)wet=(wet*3+tape_read(d,offset/3))/4;
 d->tape_lp+=qmul(wet-d->tape_lp,d->p.echo_type==2?3800:18000-d->p.wear*130);d->tape_dc+=(d->tape_lp-d->tape_dc)/256;
 int32_t loop=d->tape_lp-d->tape_dc;
 d->delay[d->write]=(int16_t)(d->tape&&d->p.echo_type?((d->mods&AN_FREEZE)?wet:soft(dry*3/4+qmul(clip(loop,-32767,32767),d->fb_q15))):0);
 d->write=(d->write+1)&(AN_DELAY_LEN-1);
 d->wet_previous=d->wet;d->wet=d->tape&&d->p.echo_type?loop:0;
 if(d->rev_type!=d->p.verb){
  for(int j=0;j<6;j++)d->rev_pos[j]=0;
  for(int j=0;j<4;j++)d->rev_lp[j]=0;
  for(uint32_t j=0;j<AN_REV_LEN;j++)d->rev[j]=0;
  d->rev_type=(uint8_t)d->p.verb;
 }
 d->rev_previous=d->rev_wet;d->rev_wet=reverb(d,clip(dry/2+qmul(d->wet,d->mix_q15)/2,-30000,30000));
}
/* One selectable insert. Delay/reverb remain dedicated; this short line
   is shared by comb, resonator, stutter and dual-head octave shifter. */
static int32_t insert_fx(AnDSP*d,int32_t x){
 int type=d->p.insert,amt=d->insert_amount; if(d->mods&AN_STUTTER){type=9;amt=100;}
 if(!type||!amt||type==7||d->p.motionfx)return x;
 int32_t v=x;uint32_t w=d->inswrite;
 switch(type){
 case 1:v=qmul(x,sine(d->phase2));break;
 case 2:{/* Low-cost quadrature approximation, not a full-band Hilbert shifter. */
  int a=x-qmul(d->allpass[0],22000);int ap=d->allpass[0]+qmul(a,22000);d->allpass[0]=clip(a,-32767,32767);
  d->insphase+=3000000u+(uint32_t)amt*70000u;v=(qmul(x,sine(d->insphase))+qmul(clip(ap,-32767,32767),sine(d->insphase+0x40000000u)))/2;break;}
 case 3:{int bits=2+amt/12;int mask=(1<<bits)-1;v=(x&~mask);break;}
 case 4:if(++d->inscount>=(uint32_t)(1+amt/2)){d->insert_hold=x;d->inscount=0;}v=d->insert_hold;break;
 case 5:case 6:{uint32_t len=(uint32_t)(20+(100-amt)*8);v=d->insertbuf[(w-len)&(AN_INSERT_LEN-1)];d->insertbuf[w]=(int16_t)soft(x+qmul(v,type==6?29400:21000));d->inswrite=(w+1)&(AN_INSERT_LEN-1);v=clip((x+v*2)/2,-32767,32767);break;}
 case 8:{int g=12000+(sine(d->lfo)*8000>>15);for(int j=0;j<4;j++){int a=clip(v-qmul(d->allpass[j],g),-32767,32767);v=clip(d->allpass[j]+qmul(a,g),-32767,32767);d->allpass[j]=a;}break;}
 case 9:{uint32_t len=(uint32_t)(160+(100-amt)*7);if(d->inscount<len)d->insertbuf[d->inscount]=(int16_t)x;else v=d->insertbuf[(d->inscount-len)%len];if(++d->inscount>=len*5)d->inscount=0;break;}
 case 10:{/* Dual-window octave-up pitch shifting on a short line. */
  d->insertbuf[w]=(int16_t)x;d->inswrite=(w+1)&(AN_INSERT_LEN-1);uint32_t p=(d->insphase++)&511,q=(p+256)&511;
  int a=d->insertbuf[(w-540+p)&(AN_INSERT_LEN-1)],b=d->insertbuf[(w-540+q)&(AN_INSERT_LEN-1)];
  int win=p<256?(int)p:512-(int)p;v=(a*win+b*(256-win))/256;break;}
 case 11:d->insert_lp+=qmul(x-d->insert_lp,clip(800+(sine(d->lfo)+32768)/4,500,20000));v=d->insert_lp;break;
 case 12:if(++d->inscount>=1+(d->rng&31)){d->inscount=0;d->insert_hold=x;}v=(d->insert_hold+qmul(x,sine(d->phase2)))/2;break;
 default:break;
 }
 return lerp(x,clip(v,-32767,32767),amt*256/100);
}
/* Four bounded synth voices; shared modulation, per-note ADSR/filter state.
   The oscillator and filter architectures are original lightweight analog-style models. */
static int32_t synth_sample(AnDSP*d){
 const AnParams*p=&d->p;int sum=0,active=0;int count=p->voice_mode?1:AN_VOICES;
 for(int j=0;j<AN_VOICES;j++){
  AnVoice*v=&d->voices[j];if(j>=count){v->stage=v->gate=0;continue;}if(!v->stage)continue;
  if(v->left){v->env+=v->step;if(!--v->left){v->env=v->goal;
   if(v->stage==1)voice_segment(v,2,p->sustain*32767/100,p->decay);
   else if(v->stage==2)v->stage=3;else if(v->stage==4){v->stage=0;continue;}}}
  active=1;
  int slew=8+p->glide*20;
  int a=(int)v->target-(int)v->inc,b=(int)v->target2-(int)v->inc2;
  v->inc=(uint32_t)((int)v->inc+a/slew+(a>0&&a<slew)-(a<0&&a>-slew));
  v->inc2=(uint32_t)((int)v->inc2+b/slew+(b>0&&b<slew)-(b<0&&b>-slew));
  v->phase+=v->inc;v->phase2+=v->inc2;v->phase3+=v->inc/2;
  int x=wave_at(d->morph,v->phase+(uint32_t)(sine(v->phase2)*p->fm*64),v->inc);
  int y=wave_at(p->wave2*1024/100,v->phase2,v->inc2);
  if(p->pwm_amt){uint32_t shift=(uint32_t)clip(32768+tri(d->lfo)*p->pwm_amt/120,3000,62000)*65536u;int m=mip_for(v->inc);int pulse=clip(read_wave(2,m,v->phase)-read_wave(2,m,v->phase+shift),-32767,32767);x=lerp(x,pulse,p->pwm_amt*256/100);}
  x=lerp(x,y,p->blend*256/100);
  if(p->sub||p->voicing==2)x=lerp(x,wave_at(p->voicing==2?512:0,v->phase3,v->inc/2),clip(p->sub*2+(p->voicing==2?32:0),0,220));
  if(p->noise)x=lerp(x,rnd(d),p->noise);
  if(d->subtick==0){
   int goal=!v->gate?0:v->filter_stage==1?32767:p->envsustain*32767/100;
   int ms=!v->gate?p->envrelease:v->filter_stage==1?p->envattack:p->envdecay;int step=clip(32767/clip(ms*AN_RATE/16000,1,20000),1,32767);
   v->filter_env+=clip(goal-v->filter_env,-step,step);if(v->filter_stage==1&&v->filter_env==32767)v->filter_stage=2;
  }
  int tone=clip(d->synth_tone+v->filter_env*p->envamt/65536,0,100);
  int fk=clip(600+tone*260,600,28000);
  int fb=p->resonance*(p->voicing==2?270:190);
  int in=clip(x-qmul(v->lp[0]-v->lp[p->voicing==2?3:1],fb),-32767,32767);
  if(p->voicing==2)in=soft(in*2);
  int stages=p->voicing==2?4:2;for(int k=0;k<stages;k++){v->lp[k]+=qmul(in-v->lp[k],fk);in=v->lp[k];}
  switch(p->filter){case 1:x=clip(x-v->lp[0],-32767,32767);break;case 2:x=clip((v->lp[0]-v->lp[1])*3,-32767,32767);break;case 3:x=clip(x-(v->lp[0]-v->lp[1]),-32767,32767);break;default:x=in;break;}
  sum+=qmul(qmul(x,v->env>>16),v->velocity*258);
 }
 d->active=(uint8_t)active;return qmul(soft(sum/(count==1?1:2)),d->amp);
}
/* SURGE is key-gated, never a fixed sequence: release immediately begins
   a synthetic transient plus downward pitch/noise tail. */
static int32_t surge_sample(AnDSP*d){
 if(!d->surge_stage)return 0;
 int energy=d->surge_energy;int env,hit=0;
 if(d->surge_stage==1){
  uint32_t n=d->surge_rise_samples;if(d->surge_pos<n)d->surge_pos++;
  energy=(int)((uint64_t)d->surge_pos*32767/(n?n:1));env=1200+energy*30/32;
 }else{
  uint32_t n=d->surge_fall_samples;if(d->surge_release<n)d->surge_release++;
  int rem=32767-(int)((uint64_t)d->surge_release*32767/(n?n:1));energy=qmul(d->surge_start,rem);
  env=qmul(rem,6000+d->surge_start*3/4);hit=qmul(d->surge_hit,3000+d->surge_start*9/10)*d->p.impact/100;
  d->surge_hit-=1+(d->surge_hit>>8);if(d->surge_hit<0)d->surge_hit=0;
  if(d->surge_release>=n){d->surge_stage=d->active=0;d->surge_energy=0;return 0;}
 }
 d->surge_energy=energy;d->env=env;
 d->inc=(uint32_t)((int32_t)d->inc+((int32_t)d->target_inc-(int32_t)d->inc)/8);d->phase+=d->inc;d->phase2+=d->inc*2u;d->phase3+=d->inc/3;
 int noise=rnd(d);d->noise_value+=(noise-d->noise_value)/8;
 int tone=clip(1000+energy*3/4,1000,26000);d->lp1+=qmul(noise-d->lp1,tone);
 int tex=d->p.texture*256/100;int x=lerp(sine(d->phase),clip((noise-d->lp1)*2,-32767,32767),tex);
 if(d->engine==14||d->engine==17)x=lerp(x,sine(d->phase3),100);
 if(d->engine==16)x=lerp(x,qmul(sine(d->phase),sine(d->phase2)),130);
 int transient=lerp(sine(d->phase3),noise,tex);return qmul(soft(qmul(x,env)+qmul(transient,hit)),d->velocity);
}
static int color_fx(AnDSP*d,int x){
 if(!x&&!d->active)return 0;
 int a=d->p.coloramt,v=x;switch(d->p.colorfx){
 case 1:v=soft(x*(100+a)/70);break;
 case 2:v=soft(x*(100+a*2)/60+qmul(x,x)/5)-1000;break;
 case 3:v=clip(x*(1+a/16),-20000,20000);break;
 case 4:d->decay_lp+=qmul(x-d->decay_lp,5000);v=soft((x-d->decay_lp)*3);break;
 case 5:{int absx=x<0?-x:x;d->squash_env+=(absx-d->squash_env)/(absx>d->squash_env?32:512);v=x*18000/(18000+d->squash_env);v=soft(v*2);break;}
 default:return x;}
 return lerp(x,clip(v,-32767,32767),a*256/100);
}
static int motion_fx(AnDSP*d,int x){
 int a=d->p.motionamt,type=d->p.motionfx,v=x;d->chorus_side=0;if(!type||!a)return x;
 int l=sine(d->motion_phase);
 if(type<=3){uint32_t w=d->inswrite;d->insertbuf[w]=(int16_t)x;int span=type==2?550:330,depth=type==2?130:170;int n=span*256+l*depth/128,n2=span*256-l*depth/128;
  uint32_t ip=(w-(unsigned)(n>>8))&(AN_INSERT_LEN-1),iq=(w-(unsigned)(n2>>8))&(AN_INSERT_LEN-1);
  v=lerp(d->insertbuf[ip],d->insertbuf[(ip-1)&(AN_INSERT_LEN-1)],n&255);int u=lerp(d->insertbuf[iq],d->insertbuf[(iq-1)&(AN_INSERT_LEN-1)],n2&255);
  d->inswrite=(w+1)&(AN_INSERT_LEN-1);if(type==1||type==2)d->chorus_side=(v-u)*a/400;
 }else if(type==4){int g=12000+l/5;for(int j=0;j<4;j++){int t=clip(v-qmul(d->allpass[j],g),-32767,32767);v=clip(d->allpass[j]+qmul(t,g),-32767,32767);d->allpass[j]=t;}}
 else if(type==5)v=qmul(x,(l+32768)/2);else v=qmul(x,sine(d->phase2+d->motion_phase*31u));
 return lerp(x,v,a*256/100);
}
static int decay_fx(AnDSP*d,int x){
 int a=d->p.decayamt,v=x;if(!d->p.decayfx||!a)return x;
 int n=rnd(d);switch(d->p.decayfx){
 case 1:d->decay_dc+=qmul(x-d->decay_dc,7500);v=d->decay_dc+n/14;v=qmul(clip(v,-32767,32767),30000+sine(d->wow)/20);break;
 case 2:v=x+n/50;if((d->rng&1023)<3)v+=n/2;break;
 case 3:v=(d->rng&2047)<35?0:qmul(x,25000+sine(d->wow)/5);break;
 case 4:d->decay_lp+=qmul(x-d->decay_lp,2800);d->decay_dc+=qmul(x-d->decay_dc,12500);v=soft((d->decay_dc-d->decay_lp)*3+n/10);break;
 case 5:{int bits=3+a/8;v=x&~((1<<bits)-1);break;}
 }
 /* Noise follows the played signal, never produces a constant idle floor. */
 if(!d->active&&x==0)v=0;
 return lerp(x,clip(v,-32767,32767),a*256/100);
}
int16_t an_sample(AnDSP*d){
 if(++d->subtick>=16){d->subtick=0;control(d);}
 int32_t dry=0;
 if(d->engine>=AN_CHROMA)dry=synth_sample(d);else if(d->engine>=AN_SURGE)dry=surge_sample(d);else if(d->active){
  if(d->env_left){
   d->env_q16+=d->env_step;
   if(!--d->env_left){
    d->env_q16=d->env_goal;
    if(d->stage==1)segment(d,2,d->p.sustain*32767/100,d->p.decay);
    else if(d->stage==2){if(d->p.oneshot||!d->gate)segment(d,4,0,d->p.release);else d->stage=3;}
    else if(d->stage==4){d->active=0;d->stage=0;}
   }
  }
  d->env=d->env_q16>>16;
  /* A linear-ish short slew between control-rate targets suppresses zipper noise.
     Deliberately fast transitions on classic square LFO, but no semitone steps. */
  int slew=d->engine>=AN_SFX_COUNT?8+d->p.glide*20:8;
  int32_t a=(int32_t)d->target_inc-(int32_t)d->inc,b=(int32_t)d->target_inc2-(int32_t)d->inc2;
  d->inc=(uint32_t)((int32_t)d->inc+a/slew+(a>0&&a<slew)-(a<0&&a>-slew));
  d->inc2=(uint32_t)((int32_t)d->inc2+b/slew+(b>0&&b<slew)-(b<0&&b>-slew));
  d->phase+=d->inc;d->phase2+=d->inc2;
  int32_t x,y=sine(d->phase2);
  if(d->engine<6){
   /* Bandlimited pulse via two phase-offset saws. Asymmetric duty and
      a little triangle bleed emulate a simple analog oscillator. */
   int m=mip_for(d->inc);x=(read_wave(2,m,d->phase)-read_wave(2,m,d->phase+(uint32_t)d->pwm*65536u))/2;
   x=clip(x*2,-32767,32767);x=lerp(read_wave(1,m,d->phase),x,208+d->p.wave*47/100);
  }else{
   int f=d->engine/6,k=d->engine%6;
   x=wave_at(d->morph,d->phase,d->inc);
   int32_t v=wave_at(clip(d->morph+256,0,1024),d->phase2,d->inc2);
   x=lerp(x,v,d->p.blend*256/100);
   int ch=d->p.character;
   if(f==1||f==3||f==7||f==10)x=lerp(x,sine(d->phase+(uint32_t)(y*ch*256)),ch*2);
   if(f==2){if(k==1||k==2||k==5)x=qmul(x,d->lfo<0x30000000u?32767:2500);if(k==4)x=qmul(x,y);}
   if(f==3&&k!=4)x=lerp(x,qmul(x,y),ch*2);
   if(f==4){int shift=3+ch/15;x=(x>>shift)*(1<<shift);if(k==2||k==4)x=qmul(x,d->lfo<0x60000000u?32767:0);}
   if(f==5)x=lerp(x,qmul(x,v),ch);
   if(f==6&&k==3)x=qmul(x,y);
   if(f==7)x=lerp(x,qmul(x,y),ch);
   if(f>=8&&d->p.sub){d->phase3+=d->inc/2;x=lerp(x,sine(d->phase3),d->p.sub*2);}
  }
  int f=d->engine/6;
  int noise=rnd(d);d->noise_value+=(noise-d->noise_value)/4;
  int noiseamt=d->p.noise;if(f==2||f==6||f==7)noiseamt=clip(noiseamt*2,0,245);
  x=lerp(x,noise,noiseamt);
  if(d->mods&AN_RING)x=qmul(x,y);
  /* Stable cascaded one-poles with bounded feedback. Low/high/band/notch. */
  int res=d->p.resonance*240;
  int32_t drive_in=clip(x-qmul(d->lp1-d->lp2,res),-32767,32767);
  d->lp1+=qmul(drive_in-d->lp1,d->filter_k);d->lp2+=qmul(d->lp1-d->lp2,d->filter_k);
  int bp=clip((d->lp1-d->lp2)*3,-32767,32767);
  switch(d->p.filter){case 1:x=clip(x-d->lp1,-32767,32767);break;case 2:x=bp;break;case 3:x=clip(x-bp/2,-32767,32767);break;default:x=d->lp2;break;}
  if(f==7){/* Second moving formant band, coupled to color and LFO. */
   int fk=clip(d->filter_k/2+3000+(tri(d->lfo)>>4),1000,20000);
   d->filter2a+=qmul(x-d->filter2a,fk);d->filter2b+=qmul(d->filter2a-d->filter2b,fk);
   x=clip(x/2+(d->filter2a-d->filter2b)*4,-32767,32767);
  }
  x=soft((x*(d->drive>>2))>>13);
  dry=qmul(qmul(qmul(x,d->env),d->velocity),d->amp);
 }
 dry=insert_fx(d,dry);
 if(d->p.fxorder==1)dry=color_fx(d,motion_fx(d,decay_fx(d,dry)));
 else if(d->p.fxorder==2)dry=motion_fx(d,decay_fx(d,color_fx(d,dry)));
 else dry=decay_fx(d,motion_fx(d,color_fx(d,dry)));
 int32_t prev=d->previous_dry;d->previous_dry=dry;
 if(d->fx_half){fx(d,(prev+dry)/2);d->fx_half=0;}else d->fx_half=1;
 int32_t wet=d->fx_half?(d->wet+d->wet_previous)/2:d->wet;
 int32_t rv=d->fx_half?(d->rev_wet+d->rev_previous)/2:d->rev_wet;
 int32_t out=qmul(soft(dry+qmul(wet,d->mix_q15)+qmul(clip(rv,-32767,32767),d->verb_amount)),d->output_gain);
 d->stereo_side=qmul(qmul(clip(d->rev_side,-32767,32767),d->verb_amount),d->output_gain)/2+qmul(d->chorus_side,d->output_gain);
 int a=out<0?-out:out;if(a>d->level)d->level=a;else if(d->level>0)d->level-=1+(d->level>>10);
 return (int16_t)clip(out,-24500,24500);
}
void an_audio(AnDSP*d,int16_t*stereo,uint32_t frames){for(uint32_t i=0;i<frames;i++){int16_t s=an_sample(d);stereo[2*i]=(int16_t)clip(s+d->stereo_side,-24500,24500);stereo[2*i+1]=(int16_t)clip(s-d->stereo_side,-24500,24500);}}

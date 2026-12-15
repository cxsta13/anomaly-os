#include "dsp.h"
#include <stddef.h>
typedef struct {const char*name;uint16_t offset;int16_t lo,hi,step;uint8_t format;} Field;
enum {NUM,PCT,HZ,MS,RATE,SHAPE,ROUTE,SYNC,VERB,BOOL,HEADS,RATIO,FILTER,SRC,INSERT,ARPMODE,ARPDIV,PERF,VOICING,VOICEMODE,COLORFX,MOTIONFX,DECAYFX,ECHOTYPE,ORDER};
#define F(name,f,lo,hi,step,fmt) {name,offsetof(AnParams,f),lo,hi,step,fmt}
#define PI(name) F(name,pitch,40,3500,10,HZ)
#define MO(name) F(name,motion,1,300,1,RATE)
#define PC(name,f) F(name,f,0,100,2,PCT)
#define CH(name) F(name,character,5,95,2,PCT)
#define RA(name) F(name,ratio,25,400,5,RATIO)
#define AD(name,f,lo,hi,step) F(name,f,lo,hi,step,MS)
static const Field mainfields[4][4]={
 {PI("PITCH"),MO("RATE"),PC("DEPTH",depth),PC("TONE",color)},
 {PI("FREQ"),MO("MOTION"),PC("DEPTH",depth),PC("MORPH",wave)},
 {AD("RISE",rise,20,12000,50),AD("FALL",fall,20,12000,50),PC("IMPACT",impact),PC("TEXTURE",texture)},
 {PC("CUTOFF",color),PC("RES",resonance),PC("DRIFT",drift),PC("DRIVE",drive)}
};
static const Field fields[AN_PAGE_COUNT][4]={
 {PI("PITCH"),MO("MOTION"),PC("DEPTH",depth),PC("TONE",color)},
 {PC("WAVE",wave),PC("BLEND",blend),RA("RATIO"),CH("SHAPE")},
 {AD("ATTACK",attack,2,2000,5),AD("DECAY",decay,5,3000,10),PC("SUSTAIN",sustain),AD("RELEASE",release,5,3000,10)},
 {F("SHAPE",shape,0,9,1,SHAPE),F("TARGET",route,0,7,1,ROUTE),MO("RATE"),PC("DEPTH",depth)},
 {F("SHAPE",lfo2shape,0,9,1,SHAPE),F("TARGET",lfo2route,0,7,1,ROUTE),F("RATE",lfo2rate,1,300,1,RATE),PC("DEPTH",lfo2depth)},
 {F("TIME",time,25,AN_DELAY_MAX_MS,10,MS),F("FEEDBACK",feedback,0,105,2,PCT),PC("MIX",mix),F("SYNC",echo_sync,0,9,1,SYNC)},
 {F("HEADS",heads,1,3,1,HEADS),PC("WEAR",wear),PC("WOW",wow_amt),PC("FLUTTER",flutter_amt)},
 {F("TYPE",verb,0,3,1,VERB),PC("MIX",verbmix),PC("DECAY",verbdecay),PC("TONE",verbtone)},
 {PC("DRIVE",drive),PC("NOISE",noise),PC("DRIFT",drift),PC("TONE",color)},
 {F("LFO1SYNC",sync,0,AN_DIV_COUNT-1,1,SYNC),F("LFO2SYNC",lfo2sync,0,AN_DIV_COUNT-1,1,SYNC),F("ECHOSYNC",echo_sync,0,9,1,SYNC),PC("GLIDE",glide)},
 {F("TYPE",filter,0,3,1,FILTER),PC("CUTOFF",color),F("RES",resonance,0,95,2,PCT),F("ENV AMT",envamt,-100,100,2,PCT)},
 {AD("ATTACK",envattack,2,2000,5),AD("DECAY",envdecay,5,3000,10),PC("SUSTAIN",envsustain),AD("RELEASE",envrelease,5,3000,10)},
 {F("SOURCE",mod1src,0,4,1,SRC),F("TARGET",mod1dst,0,7,1,ROUTE),F("AMOUNT",mod1amt,-100,100,2,PCT),PC("SUB",sub)},
 {F("SOURCE",mod2src,0,4,1,SRC),F("TARGET",mod2dst,0,7,1,ROUTE),F("AMOUNT",mod2amt,-100,100,2,PCT),PC("GLIDE",glide)},
 {F("TYPE",insert,0,12,1,INSERT),PC("AMOUNT",insertamt),PC("DRIVE",drive),PC("NOISE",noise)},
 {F("PATTERN",arpmode,0,5,1,ARPMODE),F("DIV",arpdiv,0,4,1,ARPDIV),F("GATE",arpgate,5,100,2,PCT),F("SWING",arpswing,0,48,2,PCT)},
 {F("OCTAVES",arpoct,1,4,1,NUM),PC("PROB",arpprob),F("RATCHET",arpratchet,1,4,1,NUM),F("PATTERN",arpmode,0,5,1,ARPMODE)},
 {PC("MASTER FX",mix),PC("REVERB",verbmix),PC("GLIDE",glide),PC("DEPTH",depth)},
 {PC("DRIFT",drift),PC("DRIVE",drive),PC("FEEDBACK",feedback),PC("REVERB",verbmix)},
 {PI("PITCH"),MO("RATE"),PC("DEPTH",depth),PC("TONE",color)},
 {PI("PITCH"),MO("RATE"),PC("DEPTH",depth),PC("TONE",color)},
 {PC("WAVE 2",wave2),F("OCTAVE",osc2oct,-2,2,1,NUM),F("DETUNE",detune,-50,50,1,NUM),RA("RATIO")},
 {F("MODEL",voicing,0,2,1,VOICING),F("VOICES",voice_mode,0,2,1,VOICEMODE),PC("GLIDE",glide),PC("DRIFT",drift)},
 {F("RISE SYNC",rise_sync,0,AN_DIV_COUNT-1,1,SYNC),F("FALL SYNC",fall_sync,0,AN_DIV_COUNT-1,1,SYNC),AD("RISE",rise,20,12000,50),AD("FALL",fall,20,12000,50)},
 {F("TYPE",colorfx,0,5,1,COLORFX),PC("AMOUNT",coloramt),PC("DRIVE",drive),PC("DRIFT",drift)},
 {F("TYPE",motionfx,0,6,1,MOTIONFX),PC("AMOUNT",motionamt),F("RATE",motionrate,1,300,1,RATE),F("SYNC",motionsync,0,AN_DIV_COUNT-1,1,SYNC)},
 {F("TYPE",decayfx,0,5,1,DECAYFX),PC("AMOUNT",decayamt),PC("WOW",wow_amt),PC("FLUTTER",flutter_amt)},
 {F("ORDER",fxorder,0,2,1,ORDER),F("ECHO TYPE",echo_type,0,4,1,ECHOTYPE),PC("ECHO MIX",mix),PC("VERB MIX",verbmix)}
};
static const Field dubosc[4]={PC("PULSE",wave),CH("WIDTH"),PC("LFO2 AMT",lfo2depth),PC("DRIVE",drive)};
static const Field synthosc[4]={PC("WAVE 1",wave),PC("BLEND",blend),PC("FM",fm),PC("PWM",pwm_amt)};
static const Field*field(int page,int k,int e){
 if(page==AN_MAIN)return &mainfields[an_family(e)][k];
 if(page==AN_OSC&&e>=AN_CHROMA)return &synthosc[k];
 return page==AN_OSC&&e<6?&dubosc[k]:&fields[page][k];
}
const char*an_param_name(int page,int k,int engine){return field(page,k,engine)->name;}
static void strcopy(char*out,const char*s){while((*out++=*s++));}
static char* num(char*out,int v){char b[12];int n=0;if(v<0){*out++='-';v=-v;}do{b[n++]=(char)('0'+v%10);v/=10;}while(v);while(n)*out++=b[--n];*out=0;return out;}
static void decimal(char*out,int v,int div){out=num(out,v/div);*out++='.';if(div==100)*out++=(char)('0'+(v/10)%10);*out++=(char)('0'+v%10);*out=0;}
static const char*const filters[]={"LOW PASS","HIGH PASS","BAND PASS","NOTCH"},*const sources[]={"LFO 1","LFO 2","MOD ENV","VELOCITY","PRESSURE"},*const arpdivs[]={"1/4","1/8","1/16","1/32","1/8 T"};
void an_param_text(const AnDSP*d,int page,int k,char*out){
 const Field*f=field(page,k,d->engine);int v=*(const int16_t*)((const char*)&d->p+f->offset);
 switch(f->format){
 case SHAPE:strcopy(out,an_shapes[v]);break;case ROUTE:strcopy(out,an_routes[v]);break;case SYNC:strcopy(out,an_divisions[v]);break;case VERB:strcopy(out,an_verbs[v]);break;
 case PERF:strcopy(out,an_perfnames[v]);break;case FILTER:strcopy(out,filters[v]);break;case SRC:strcopy(out,sources[v]);break;case INSERT:strcopy(out,an_inserts[v]);break;case ARPMODE:strcopy(out,an_arpnames[v]);break;case ARPDIV:strcopy(out,arpdivs[v]);break;
 case VOICING:strcopy(out,((const char*[]){"POLY 5","DCO 60","LADDER"})[v]);break;
 case VOICEMODE:strcopy(out,((const char*[]){"POLY 4","MONO","LEGATO"})[v]);break;
 case COLORFX:strcopy(out,((const char*[]){"OFF","PREAMP","TUBE","FUZZ","HOWL","SQUASH"})[v]);break;
 case MOTIONFX:strcopy(out,((const char*[]){"OFF","CHORUS","DOUBLER","VIBRATO","PHASER","TREMOLO","RING"})[v]);break;
 case DECAYFX:strcopy(out,((const char*[]){"OFF","CASSETTE","VINYL","BROKEN","RADIO","DIGITAL"})[v]);break;
 case ECHOTYPE:strcopy(out,((const char*[]){"OFF","TAPE","BBD","REVERSE","FRACTURE"})[v]);break;
 case ORDER:strcopy(out,((const char*[]){"C M D S","D M C S","C D M S"})[v]);break;
 case BOOL:strcopy(out,v?"ONE":"GATE");break;case RATE:decimal(out,v,10);break;case RATIO:decimal(out,v,100);break;
 case PCT:out=num(out,v);strcopy(out,"%");break;
 case MS:if(page==AN_ECHO&&k==0)v=an_delay_ms(d);
 if(f->offset==offsetof(AnParams,rise))v=an_duration_ms(d,v,d->p.rise_sync);
 if(f->offset==offsetof(AnParams,fall))v=an_duration_ms(d,v,d->p.fall_sync);
 out=num(out,v);strcopy(out,"MS");break;
 case HZ:out=num(out,v);strcopy(out,"HZ");break;
 default:num(out,v);break;
 }
}
void an_edit(AnDSP*d,int page,int k,int delta){
 const Field*f=field(page,k,d->engine);int16_t*p=(int16_t*)((char*)&d->p+f->offset);
 int v=*p+delta*f->step;
 if(f->offset==offsetof(AnParams,pitch))v=*p+delta*(d->engine>=AN_SFX_COUNT?1:*p/45+2);
 *p=(int16_t)(v<f->lo?f->lo:v>f->hi?f->hi:v);
 if(page==AN_ECHO&&k==0)d->p.echo_sync=0;
 if(f->offset==offsetof(AnParams,rise))d->p.rise_sync=0;
 if(f->offset==offsetof(AnParams,fall))d->p.fall_sync=0;
}
static int randspan(uint32_t*s,int n){uint32_t r=*s;r^=r<<13;r^=r>>17;r^=r<<5;*s=r;return (int)(r%(uint32_t)(2*n+1))-n;}
void an_mutate(AnParams*p,uint32_t*seed,int strong){
 int z=strong?35:9;
 p->pitch=(int16_t)(p->pitch+p->pitch*randspan(seed,z)/100);
 p->wave+=(int16_t)randspan(seed,z);p->depth+=(int16_t)randspan(seed,z);p->motion+=(int16_t)randspan(seed,z);p->color+=(int16_t)randspan(seed,z);
 p->character+=(int16_t)randspan(seed,z);p->blend+=(int16_t)randspan(seed,z);p->noise+=(int16_t)randspan(seed,z/2);
 p->resonance+=(int16_t)randspan(seed,z/2);p->feedback+=(int16_t)randspan(seed,z/3);p->lfo2depth+=(int16_t)randspan(seed,z);p->insertamt+=(int16_t)randspan(seed,z);
 if(strong){p->shape=(int16_t)((*seed>>10)%10);p->ratio=(int16_t)(100+randspan(seed,75));p->insert=(int16_t)((*seed>>19)%13);}
 an_sanitize(p);
}

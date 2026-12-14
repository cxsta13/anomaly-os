#include "dsp.h"
#include <stddef.h>
/* Uniform four-knob pages, with the same mapping for the LCD and host labels. */
typedef struct {const char*name;uint16_t offset;int16_t lo,hi,step;uint8_t format;} Field;
enum {NUM,PCT,HZ,MS,RATE,SHAPE,ROUTE,SYNC,VERB,BOOL,HEADS,RATIO};
#define F(name,f,lo,hi,step,fmt) {name,offsetof(AnParams,f),lo,hi,step,fmt}
static const Field fields[AN_PAGE_COUNT][4]={
 {F("PITCH",pitch,40,3500,10,HZ),F("MOTION",motion,1,300,1,RATE),F("DEPTH",depth,0,100,2,PCT),F("TONE",color,0,100,2,PCT)},
 {F("WAVE",wave,0,100,2,PCT),F("BLEND",blend,0,100,2,PCT),F("RATIO",ratio,25,400,5,RATIO),F("SHAPE",character,5,95,2,PCT)},
 {F("ATTACK",attack,2,2000,5,MS),F("DECAY",decay,5,3000,10,MS),F("SUSTAIN",sustain,0,100,2,PCT),F("RELEASE",release,5,3000,10,MS)},
 {F("SHAPE",shape,0,5,1,SHAPE),F("TARGET",route,0,4,1,ROUTE),F("RATE",motion,1,300,1,RATE),F("DEPTH",depth,0,100,2,PCT)},
 {F("SHAPE",lfo2shape,0,5,1,SHAPE),F("TARGET",lfo2route,0,4,1,ROUTE),F("RATE",lfo2rate,1,300,1,RATE),F("DEPTH",lfo2depth,0,100,2,PCT)},
 {F("TIME",time,25,AN_DELAY_MAX_MS,10,MS),F("FEEDBACK",feedback,0,105,2,PCT),F("MIX",mix,0,100,2,PCT),F("SYNC",echo_sync,0,7,1,SYNC)},
 {F("HEADS",heads,1,3,1,HEADS),F("WEAR",wear,0,100,2,PCT),F("WOW",wow_amt,0,100,2,PCT),F("FLUTTER",flutter_amt,0,100,2,PCT)},
 {F("TYPE",verb,0,3,1,VERB),F("MIX",verbmix,0,100,2,PCT),F("DECAY",verbdecay,0,100,2,PCT),F("TONE",verbtone,0,100,2,PCT)},
 {F("DRIVE",drive,0,100,2,PCT),F("NOISE",noise,0,100,2,PCT),F("ENV MODE",oneshot,0,1,1,BOOL),F("TONE",color,0,100,2,PCT)},
 {F("LFO1SYNC",sync,0,7,1,SYNC),F("LFO2SYNC",lfo2sync,0,7,1,SYNC),F("ECHOSYNC",echo_sync,0,7,1,SYNC),F("ENV MODE",oneshot,0,1,1,BOOL)}
};
static const Field dubosc[4]={F("PULSE",wave,0,100,2,PCT),F("WIDTH",character,5,95,2,PCT),F("LFO2 AMT",lfo2depth,0,100,2,PCT),F("DRIVE",drive,0,100,2,PCT)};
static const Field*field(int page,int k,int e){return page==AN_OSC&&e<6?&dubosc[k]:&fields[page][k];}
const char*an_param_name(int page,int k,int engine){return field(page,k,engine)->name;}
static void strcopy(char*out,const char*s){while((*out++=*s++));}
static char* num(char*out,int v){char b[12];int n=0;if(v<0){*out++='-';v=-v;}do{b[n++]=(char)('0'+v%10);v/=10;}while(v);while(n)*out++=b[--n];*out=0;return out;}
static void decimal(char*out,int v,int div){out=num(out,v/div);*out++='.';if(div==100)*out++=(char)('0'+(v/10)%10);*out++=(char)('0'+v%10);*out=0;}
void an_param_text(const AnDSP*d,int page,int k,char*out){
 const Field*f=field(page,k,d->engine);int v=*(const int16_t*)((const char*)&d->p+f->offset);
 switch(f->format){
 case SHAPE:strcopy(out,an_shapes[v]);break;case ROUTE:strcopy(out,an_routes[v]);break;case SYNC:strcopy(out,an_divisions[v]);break;case VERB:strcopy(out,an_verbs[v]);break;
 case BOOL:strcopy(out,v?"ONE":"GATE");break;case RATE:decimal(out,v,10);break;case RATIO:decimal(out,v,100);break;
 case PCT:out=num(out,v);strcopy(out,"%");break;
 case MS:if(page==AN_ECHO&&k==0)v=an_delay_ms(d);out=num(out,v);strcopy(out,"MS");break;
 case HZ:out=num(out,v);strcopy(out,"HZ");break;
 default:num(out,v);break;
 }
}
void an_edit(AnDSP*d,int page,int k,int delta){
 const Field*f=field(page,k,d->engine);int16_t*p=(int16_t*)((char*)&d->p+f->offset);
 int v=*p+delta*f->step;
 if(f->offset==offsetof(AnParams,pitch))v=*p+delta*(*p/45+2);
 *p=(int16_t)(v<f->lo?f->lo:v>f->hi?f->hi:v);
 if(page==AN_ECHO&&k==0)d->p.echo_sync=0;
}

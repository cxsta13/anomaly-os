#include "internal.h"
#include "dsp.h"
#include "reels.h"
static void block(const Blk *b){(void)b;}
static void strike(Voice *v,const Blk *b){
    (void)b;
    for(int i=0;i<6;i++)v->ph[i]=0;
    for(int i=0;i<14;i++)v->s[i]=0;
}
static inline float unpack28(int x){return x*(x<0?-x:x)*(1.f/15876);}
static void tape28(Voice *v,const Blk *b,float *o,int n){
    int z=v->note>=56;
    const signed char *s=reels[b->algo][z];
    float age=b->k[1],w=b->k[2],f=mtof(v->pitch+b->bend)*b->isr*4096/(z?104:52);
    float d=f*(1+w*(.006f*tsin(v->age*.8f+v->r1)+.002f*tsin(v->age*8.1f+v->r2)));
    float k=(.09f+.88f*b->k[0])*(1-.54f*age);
    float gain=minf(1,v->age/(.002f+.52f*b->k[3]*b->k[3]));
    float t=v->ph[0],x=v->s[0];
    for(int j=0;j<n;j++){
        int i=(int)t;
        float a=unpack28(s[i]),y=a+(unpack28(s[(i+1)&4095])-a)*(t-i);
        x+=k*(y-x);
        o[j]=gain*(x+age*(softclip(x*2.4f)-x));
        t+=d;if(t>=4096)t-=4096;
    }
    v->ph[0]=t;v->s[0]=x;
}
static void piano28(Voice *v,const Blk *b,float *o,int n){
    const float stretch[]={.004f,.026f,.081f,.015f};
    float d=mtof(v->pitch+b->bend)*b->isr,metal=b->k[0],mute=b->k[1],hit=b->k[2],sym=b->k[3];
    for(int i=0;i<n;i++)o[i]=0;
    for(int h=0;h<6;h++){
        float r=h+1,step=d*(r+stretch[b->algo]*metal*h*h+(h==4?.33f*sym:0));
        if(step>=.48f)continue;
        float decay=(.46f+mute*6.5f)*(1+.19f*h*h)*(b->algo==3?2:1);
        float amp=exp2fx(-v->age*decay)*(h?(.24f+metal*.6f+hit*v->vamp*.36f)/r:.76f);
        if(h==5)amp*=.4f+sym*2;
        float p=v->ph[h];
        for(int i=0;i<n;i++){o[i]+=amp*tsin(p);p=fractf(p+step);}
        v->ph[h]=p;
    }
}
const InstDef inst_tape28={"MELLOTRON",{242,169,90},{"TONE","AGE","WOBBLE","SWELL"},
 {"FLUTE","CHOIR","CELLO","VIOLINS"},{{73,27,26,21},0,{3,41,92,32},{0,45,0,0},{0,3,15,50},{0,3,1,60},{0,0,0}},.69f,block,strike,tape28,0,0};
const InstDef inst_piano28={"PREPARED",{110,220,202},{"METAL","MUTE","HAMMER","RING"},
 {"FELT","BOLTS","GLASS","DAMPED"},{{56,19,72,48},0,{0,41,78,27},{0,45,0,0},{0,3,15,50},{0,3,1,60},{0,0,0}},.47f,block,strike,piano28,0,0};

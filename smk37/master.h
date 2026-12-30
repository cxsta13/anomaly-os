// Global performance controls, interpolated in the audio domain
uint8_t eq28[5]={12,12,50,12,0},analog28;
volatile unsigned live28;
volatile int midi28;
float fx28[8];
static float vintagePhase[8],vintageLP[8];
static void master28(float *l,float *r){
    static float low[2],top[2],a[2],b[2],gain[3],middle=50;
    for(int i=0;i<8;i++){
        fx28[i]+=.065f*(((live28>>i)&1)-fx28[i]);
        vintagePhase[i]=fractf(vintagePhase[i]+(.106f+.024f*i)*ISR*CTRL);
    }
    for(int i=0;i<3;i++){
        float db=eq28[4]?eq28[i==2?3:i]-12:0;
        gain[i]+=.068f*(exp2fx(db*.1660964f)-1-gain[i]);
    }
    middle+=.08f*(eq28[2]-middle);
    if(!eq28[4]&&absf(gain[0])+absf(gain[1])+absf(gain[2])<.00001f)return;
    float t=180.f*exp2fx(middle*.045f)*ISR*.5f,g=tsin(t)/tsin(t+.25f),norm=1/(1+g*(1+g));
    for(int c=0;c<2;c++){
        float *p=c?r:l;
        for(int i=0;i<CTRL;i++){
            float x=p[i],bp=(a[c]+g*(x-b[c]))*norm,lp=b[c]+g*bp;
            a[c]=2*bp-a[c];b[c]=2*lp-b[c];
            low[c]+=.0225f*(x-low[c]);top[c]+=.48f*(x-top[c]);
            p[i]+=low[c]*gain[0]+bp*gain[1]+(x-top[c])*gain[2];
        }
    }
}

#include "internal.h"
#include <stdio.h>
#include <assert.h>
extern void fx_init(f32);
extern void fx_block(f32*,f32*,const InstParams*,f32,int,int);
static void configure(int echo,int type,int feedback,int decay){
    fx_init(44100);
    for(int i=0;i<2;i++){
        st.ip[i].fx[3]=50;
        uint8_t (*q)[4]=st.rack[i];
        q[0][0]=q[1][0]=0;
        q[2][0]=echo;q[2][1]=0;q[2][2]=feedback;q[2][3]=100;
        q[3][0]=type;q[3][1]=decay;q[3][2]=42;q[3][3]=100;
    }
}
static double impulse(int type,int decay){
    configure(0,type,0,decay);
    int first=-1;
    double body=0,late=0,side=0;
    for(int n=-3200;n<132300;n+=CTRL){
        f32 l[CTRL]={0},r[CTRL]={0};
        if(!n)l[0]=r[0]=.6f;
        fx_block(l,r,&st.ip[0],90,0,0);
        for(int k=0;k<CTRL;k++){
            int t=n+k;
            assert(absf(l[k])<1 && absf(r[k])<1);
            if(t<=0)continue;
            if(first<0 && absf(l[k])>.00001f)first=t;
            double v=l[k]*l[k]+r[k]*r[k];
            if(t<22050)body+=v;else late+=v;
            side+=(l[k]-r[k])*(l[k]-r[k]);
        }
    }
    printf("type %d decay %d first %d body %.6g late %.6g side %.6g\n",type,decay,first,body,late,side);
    assert(first>0 && body>.0001 && side>.00001 && late<body);
    return late;
}
static void echo_test(int mode,int feedback){
    configure(mode,0,feedback,0);
    double width=0,early=0,late=0,end=0;
    int first=-1;
    for(int n=-3200;n<220500;n+=CTRL){
        f32 l[CTRL]={0},r[CTRL]={0};
        if(!n)l[0]=r[0]=.8f;
        if(n>=176400)st.rack[0][2][2]=0;
        fx_block(l,r,&st.ip[0],120,0,0);
        for(int k=0;k<CTRL;k++){
            int t=n+k;
            assert(absf(l[k])<1 && absf(r[k])<1);
            if(t<=1)continue;
            width+=absf(l[k]-r[k]);
            l[k]=.5f*(l[k]+r[k]);
            if(first<0&&absf(l[k])>.0001f)first=t;
            if(t<44100)early+=l[k]*l[k];
            if(t>=132300 && t<176400)late+=l[k]*l[k];
            if(t>198450)end+=l[k]*l[k];
        }
    }
    printf("echo %d fb %d first %d early %.6g late %.6g end %.6g\n",mode,feedback,first,early,late,end);
    assert(width>.001);
    assert(absf(first-(mode==2?2756:1544))<10 && early>.001 && end<1e-6);
    if(feedback==100)assert(late>early);else assert(late<early*.01);
}
int main(void){
    h1_init(44100);
    {
        int i=1;
        double short_tail=impulse(i,25),long_tail=impulse(i,90);
        assert(long_tail>short_tail*2);
    }
    echo_test(1,60);echo_test(2,75);echo_test(1,100);
    configure(1,1,100,100);
    for(int j=0;j<12000;j++)for(int a=0;a<2;a++){
        f32 l[CTRL]={0},r[CTRL]={0};
        if(!a && j%5==0)l[0]=r[0]=.9f;
        st.rack[a][2][1]=(j/64)%2?100:0;
        st.rack[a][3][0]=(j/500)%2;
        fx_block(l,r,&st.ip[a],90,a,a);
        for(int k=0;k<CTRL;k++){
            assert(absf(l[k])<3 && absf(r[k])<3);
            if(a)assert(l[k]==0 && r[k]==0);
        }
    }
    puts("Dual rack stress, wet tails, feedback release and timing PASS");
}

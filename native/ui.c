#include "ui.h"
#define RGB(r,g,b) ((uint16_t)((((r)>>3)<<11)|(((g)>>2)<<5)|((b)>>3)))
#define BG RGB(238,233,220)
#define INK RGB(41,45,46)
#define SAGE RGB(140,153,150)
#define RED RGB(208,80,56)
/* Original compact bitmap uppercase font. Each glyph stores five 7-bit columns. */
static const uint8_t font[37][5]={
 {0x7e,0x11,0x11,0x11,0x7e},{0x7f,0x49,0x49,0x49,0x36},{0x3e,0x41,0x41,0x41,0x22},{0x7f,0x41,0x41,0x22,0x1c},{0x7f,0x49,0x49,0x49,0x41},{0x7f,0x09,0x09,0x09,0x01},
 {0x3e,0x41,0x49,0x49,0x7a},{0x7f,0x08,0x08,0x08,0x7f},{0x41,0x41,0x7f,0x41,0x41},{0x20,0x40,0x41,0x3f,0x01},{0x7f,0x08,0x14,0x22,0x41},{0x7f,0x40,0x40,0x40,0x40},
 {0x7f,0x02,0x0c,0x02,0x7f},{0x7f,0x06,0x08,0x30,0x7f},{0x3e,0x41,0x41,0x41,0x3e},{0x7f,0x09,0x09,0x09,0x06},{0x3e,0x41,0x51,0x21,0x5e},{0x7f,0x09,0x19,0x29,0x46},
 {0x46,0x49,0x49,0x49,0x31},{0x01,0x01,0x7f,0x01,0x01},{0x3f,0x40,0x40,0x40,0x3f},{0x1f,0x20,0x40,0x20,0x1f},{0x3f,0x40,0x30,0x40,0x3f},{0x63,0x14,0x08,0x14,0x63},{0x07,0x08,0x70,0x08,0x07},{0x61,0x51,0x49,0x45,0x43},
 {0x3e,0x51,0x49,0x45,0x3e},{0x00,0x42,0x7f,0x40,0x00},{0x62,0x51,0x49,0x49,0x46},{0x22,0x41,0x49,0x49,0x36},{0x18,0x14,0x12,0x7f,0x10},{0x2f,0x49,0x49,0x49,0x31},{0x3e,0x49,0x49,0x49,0x30},{0x01,0x71,0x09,0x05,0x03},{0x36,0x49,0x49,0x49,0x36},{0x06,0x49,0x49,0x49,0x3e},{0,0,0,0,0}};
static int len(const char*s){int n=0;while(s[n])n++;return n;}
static void txt(AnRect r,const char*s,int x,int y,int z,uint16_t c){
 while(*s){char ch=*s++;int n=ch>='A'&&ch<='Z'?ch-'A':ch>='0'&&ch<='9'?26+ch-'0':36;
 for(int i=0;i<5;i++)for(int j=0;j<7;j++)if(font[n][i]&(1<<j))r(x+i*z,y+j*z,z,z,c);
 if(ch=='-')r(x,y+3*z,5*z,z,c);
 if(ch=='+'){r(x,y+3*z,5*z,z,c);r(x+2*z,y+z,z,5*z,c);}
 if(ch=='.')r(x+2*z,y+6*z,z,z,c);
 if(ch=='/'){for(int j=0;j<5;j++)r(x+(4-j)*z,y+(j+1)*z,z,z,c);}
 if(ch=='&'){r(x+z,y+z,3*z,z,c);r(x,y+2*z,z,2*z,c);r(x+z,y+4*z,3*z,z,c);r(x+3*z,y+3*z,z,3*z,c);}
 if(ch=='%'){r(x,y,2*z,2*z,c);r(x+3*z,y+5*z,2*z,2*z,c);for(int j=0;j<5;j++)r(x+(4-j)*z,y+(j+1)*z,z,z,c);}
 x+=6*z;
 }
}
static void number(char *b,int n){char t[8];int i=0,j=0;if(n<0){b[j++]='-';n=-n;}do{t[i++]=(char)('0'+n%10);n/=10;}while(n&&i<7);while(i)b[j++]=t[--i];b[j]=0;}
static const char *const sprites[6][13]={
 {"      ######      ","     ########     ","    ##******##    ","    #********#    ","    #**..****#    ","    #**..****#    ","    #********#    ","    ##########    ","   ############   ","   #++++++++++#   ","  ##############  ","  ##############  ",0},
 {"                  ","   ########       ","  ##++++++#####   ","  #++++++++###    ","  ##########      ","      ###         ","     ####         ","    ####          ","   ####           ","   ###            ",0},
 {"      ########      ","     ##++++++##     ","    ##+..+++++##    ","   ##++++++++++##   ","  ################  "," ##++++++++++++++## ","##*++*++*++*++*++*##","####################","  ################  ","    ############    ",0},
 {"              ##   ","            ##     ","          ##       ","        ##         ","  ################ ","  #+++++++++++*++# ","  #++#####++++*++# ","  #++#####+++++++# ","  #++.....+++++++# ","  #++#####+++##### ","  #++.....+++##### ","  ################ ",0},
 {"         ##         ","        ####        ","       ######       ","      ########      ","     ###++++###     ","    ###++++++###    ","   ###++..++++###   ","  ###+++..+++++###  ","  ##++++..++++++##  ","  ##++++++++++++##  ","   ###++++++++###   ","    ############    ","      ########      "},
 {"                  ","      ######      ","    ##########    ","   ############   ","  ##############  ","  ##############  ","  ##############  ","  ##############  ","   ############   ","    ##########    ","      ######      ",0}};
static void sprite(AnRect r,int mode,int x,int y,int scale){for(int j=0;j<13&&sprites[mode][j];j++){const char*s=sprites[mode][j];for(int i=0;s[i];i++){uint16_t c=s[i]=='#'?INK:s[i]=='+'?SAGE:s[i]=='*'?RED:BG;if(s[i]!=' ')r(x+i*scale,y+j*scale,scale,scale,c);}}}
static void line(AnRect r,int x1,int y1,int x2,int y2,uint16_t c){
 int dx=x2-x1,dy=y2-y1,n=dx<0?-dx:dx,m=dy<0?-dy:dy;if(m>n)n=m;if(!n)n=1;
 for(int i=0;i<=n;i++)r(x1+dx*i/n,y1+dy*i/n,2,2,c);
}
static void panel(AnRect r,const AnView*v){
 const AnDSP*d=v->dsp;char b[20];
 r(0,0,240,240,BG);txt(r,"ANOMALY",9,8,2,INK);
 txt(r,v->bank?"FX":"DUB",130,7,1,RED);number(b,v->slot+1);txt(r,b,151,7,1,RED);
 number(b,d->bpm);txt(r,b,191,7,1,INK);txt(r,"BPM",191,17,1,INK);
 r(9,28,222,1,SAGE);txt(r,an_pages[v->page],9,35,1,INK);
 int w=len(v->name)*12;txt(r,v->name,(240-w)/2,48,2,INK);
}
void an_draw(AnRect r,const AnView*v,int full){
 const AnDSP*d=v->dsp;int hot=d->active||d->level>150;int phase=(v->ms/80)%8;int bob=hot?(phase<4?phase:7-phase)*2:0;char b[20];int e=d->engine;
 if(full)panel(r,v);
 r(0,67,240,76,BG);
 if(v->page==AN_MAIN){
  for(int i=0;i<18;i++)r(13+(i*71+17)%214,70+(i*37+4)%58,i%5==0?2:1,i%5==0?2:1,SAGE);
  if(e<6){sprite(r,0,84,70+bob,4);for(int j=0;j<3;j++){int ext=j*10+(hot?phase:0);r(70-ext,80+j*9,3,8,hot?RED:SAGE);r(167+ext,80+j*9,3,8,hot?RED:SAGE);}}
  else {int k=e-5;if(k>5)k=2;sprite(r,k,78,69+bob,4);for(int j=0;j<5;j++){r(28+j*9,103+(j+phase)%7,4,hot?4:2,hot?RED:SAGE);r(169+j*9,103+(j+phase)%7,4,hot?4:2,hot?RED:SAGE);}}
 }else if(v->page==AN_ENV){
  int x=20,y=133,a=32+d->p.attack/25,dd=27+d->p.decay/45,rel=20+d->p.release/65;
  int sus=133-d->p.sustain*50/100;int k=x+a+dd;int z=219-rel;if(z<k)z=k;
  if(k>198)k=198;
  if(z>219)z=219;
  line(r,x,y,x+a,78,RED);line(r,x+a,78,k,sus,RED);line(r,k,sus,z,sus,RED);line(r,z,sus,219,y,RED);
 }else if(v->page==AN_LFO1||v->page==AN_LFO2||v->page==AN_OSC){
  int sh=v->page==AN_LFO1?d->p.shape:v->page==AN_LFO2?d->p.lfo2shape:(e<6?3:d->p.wave/21);
  for(int j=0;j<192;j++){int t=j%64,y=0;switch(sh){case 0:{int u=t<32?t:63-t;y=(u<16?u:32-u)*(t<32?1:-1);break;}case 1:y=t<32?t-16:48-t;break;case 2:y=t/2-16;break;case 3:y=t<32?14:-14;break;case 4:y=((j/16)*11%29)-14;break;default:y=((j/12)*7%29)-14+(t%12)/3;break;}r(24+j,103-y,2,2,hot?RED:INK);}
  int marker=(int)((v->page==AN_LFO2?d->lfo2:d->lfo)>>24);r(24+marker*192/256,77,2,53,SAGE);
 }else if(v->page==AN_ECHO||v->page==AN_TAPE){
  /* Tiny original tape transport drawing. */
  for(int reel=0;reel<2;reel++){int cx=80+80*reel;for(int j=-23;j<=23;j++)for(int i=-23;i<=23;i++){int radius=i*i+j*j;if(radius<529&&radius>360)r(cx+i,102+j,1,1,INK);if(radius<100)r(cx+i,102+j,1,1,SAGE);}
   int m=hot?phase:0;for(int j=0;j<3;j++)line(r,cx,102,cx+(j==0?m*2-7:j==1?15:-15),102+(j==0?-15:j==1?m:13),RED);}
  line(r,80,126,160,126,INK);
 }else if(v->page==AN_CLOCK){
  for(int j=0;j<4;j++){int xx=30+j*51;r(xx,90,26,26,SAGE);if((v->ms/((uint32_t)60000/d->bpm))%4==(uint32_t)j)r(xx+4,94,18,18,RED);}
 }else if(v->page==AN_VERB){
  for(int j=0;j<170;j++){int t=j%18;int a=(170-j)/7;int y=((t<9?t:18-t)-4)*a/6;r(35+j,104+y,2,2,d->p.verb?RED:SAGE);}
  txt(r,an_verbs[d->p.verb],93,124,1,INK);
 }else{
  for(int j=0;j<180;j++){int y=((j*37+j*j*3)%37)-18;r(30+j,105+y,2,2,hot?RED:INK);}
 }
 if(full){r(9,143,222,1,SAGE);
 for(int k=0;k<4;k++){
  int x=10+(k%2)*115,y=152+(k/2)*32;
  txt(r,an_param_name(v->page,k,e),x,y,1,INK);an_param_text(d,v->page,k,b);
  int z=len(b)>8?1:2;txt(r,b,x,y+11,z,INK);
 }
 r(0,221,240,19,INK);txt(r,v->latch?"LATCH":d->p.oneshot?"ONE SHOT":"GATE",8,226,1,BG);
 txt(r,d->tape?"ECHO":"ECHO OFF",80,226,1,d->tape?BG:SAGE);
 if(d->p.verb)txt(r,an_verbs[d->p.verb],140,226,1,BG);}
 int lev=d->level*23/24500;if(lev>23)lev=23;r(209,228,23,4,SAGE);if(lev>0)r(209,228,lev,4,RED);
}

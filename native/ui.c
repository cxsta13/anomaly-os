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
 txt(r,((const char*[]){"DUB SIREN","UFO","SURGE","CHROMA"})[v->bank],110,7,1,RED);number(b,v->slot+1);txt(r,b,110,17,1,RED);txt(r,v->bank==3?an_families[d->engine/6]:"SFX",128,17,1,INK);
 number(b,d->bpm);txt(r,b,191,7,1,INK);txt(r,"BPM",191,17,1,INK);
 r(9,28,222,1,SAGE);txt(r,an_pages[v->page],9,35,1,INK);
 int z=len(v->name)>18?1:2;int w=len(v->name)*6*z;txt(r,v->name,(240-w)/2,48,z,INK);
}
void an_draw(AnRect r,const AnView*v,int full){
 const AnDSP*d=v->dsp;int hot=d->active||d->level>150;int phase=(v->ms/80)%8;int bob=hot?(phase<4?phase:7-phase)*2:0;char b[20];int e=d->engine;
 if(full)panel(r,v);
 r(0,67,240,76,BG);
 if(v->page==AN_MAIN){
  for(int i=0;i<18;i++)r(13+(i*71+17)%214,70+(i*37+4)%58,i%5==0?2:1,i%5==0?2:1,SAGE);
  int f=an_family(e),k=e%6;
  if(f==0){sprite(r,0,84,70+bob,4);for(int j=0;j<3;j++){int ext=j*10+(hot?phase:0);r(70-ext,80+j*9,3,8,hot?RED:SAGE);r(167+ext,80+j*9,3,8,hot?RED:SAGE);}}
  else if(f==1){sprite(r,k==1||k==3?2:k==4?4:1,78,69+bob,4);for(int j=0;j<5;j++)r(163+j*10,102+j%3,6,hot?4:2,hot?RED:SAGE);}
  else if(f==2){
   int energy=d->surge_energy*58/32767;int x=22,y=132;
   line(r,x,y,112,77,SAGE);line(r,112,77,218,y,SAGE);
   if(d->surge_stage==1){line(r,x,y,x+90*energy/58,y-energy,RED);}
   else if(d->surge_stage==2){line(r,112,77,112+106*(32767-d->surge_energy)/32767,132-d->surge_energy*55/32767,RED);}
   sprite(r,4,99,77,2);txt(r,d->surge_stage==1?"RISING":d->surge_stage==2?"IMPACT":"HOLD / RELEASE",9,69,1,RED);
  }else{
   r(53,80,134,47,INK);r(58,85,124,26,SAGE);
   for(int j=0;j<9;j++){r(58+j*14,114,12,11,BG);if(j%3!=0)r(68+j*14,114,7,6,INK);}
   for(int j=0;j<114;j++){int t=j%24;int y=d->p.wave<35?(t<12?t:24-t):d->p.wave<65?t/2:t<12?12:0;r(62+j,105-y,1,2,hot?RED:INK);}
   for(int j=0;j<AN_VOICES;j++)r(194,82+j*11,8,8,d->voices[j].stage?RED:SAGE);
  }
 }else if(v->page==AN_ENV||v->page==AN_MODENV){
  int mod=v->page==AN_MODENV;int x=20,y=133,a=32+(mod?d->p.envattack:d->p.attack)/25,dd=27+(mod?d->p.envdecay:d->p.decay)/45,rel=20+(mod?d->p.envrelease:d->p.release)/65;
  int sus=133-(mod?d->p.envsustain:d->p.sustain)*50/100;int k=x+a+dd;int z=219-rel;if(z<k)z=k;
  if(k>198)k=198;
  if(z>219)z=219;
  line(r,x,y,x+a,78,RED);line(r,x+a,78,k,sus,RED);line(r,k,sus,z,sus,RED);line(r,z,sus,219,y,RED);
 }else if(v->page==AN_LFO1||v->page==AN_LFO2||v->page==AN_OSC||v->page==AN_OSC2){
  int sh=v->page==AN_LFO1?d->p.shape:v->page==AN_LFO2?d->p.lfo2shape:(e<6?3:(v->page==AN_OSC2?d->p.wave2:d->p.wave)/21);
  for(int j=0;j<192;j++){int t=j%64,y=0;switch(sh){case 0:{int u=t<32?t:63-t;y=(u<16?u:32-u)*(t<32?1:-1);break;}case 1:y=t<32?t-16:48-t;break;case 2:y=t/2-16;break;case 3:y=t<32?14:-14;break;case 4:y=((j/16)*11%29)-14;break;default:y=((j/12)*7%29)-14+(t%12)/3;break;}r(24+j,103-y,2,2,hot?RED:INK);}
  int marker=(int)((v->page==AN_LFO2?d->lfo2:d->lfo)>>24);r(24+marker*192/256,77,2,53,SAGE);
 }else if(v->page==AN_ECHO||v->page==AN_TAPE){
  /* Tiny original tape transport drawing. */
  for(int reel=0;reel<2;reel++){int cx=80+80*reel;for(int j=-23;j<=23;j++)for(int i=-23;i<=23;i++){int radius=i*i+j*j;if(radius<529&&radius>360)r(cx+i,102+j,1,1,INK);if(radius<100)r(cx+i,102+j,1,1,SAGE);}
   int m=hot?phase:0;for(int j=0;j<3;j++)line(r,cx,102,cx+(j==0?m*2-7:j==1?15:-15),102+(j==0?-15:j==1?m:13),RED);}
  line(r,80,126,160,126,INK);
 }else if(v->page==AN_RISE_SYNC){
  line(r,25,132,103,78,RED);line(r,103,78,137,78,SAGE);line(r,137,78,215,132,RED);
  txt(r,"HOLD",35,91,1,INK);txt(r,"RELEASE",152,91,1,INK);
 }else if(v->page==AN_RACK){
  const char*labels[]={"COLOR","MOTION","DECAY","SPACE"};int order[3][3]={{0,1,2},{2,1,0},{0,2,1}};
  for(int j=0;j<4;j++){int x=6+j*58;r(x,87,54,32,INK);txt(r,labels[j==3?3:order[d->p.fxorder][j]],x+4,100,1,BG);if(j<3)r(x+54,101,4,3,RED);}
 }else if(v->page==AN_VOICE){
  txt(r,"OSC 1  OSC 2  SUB",48,78,1,INK);line(r,52,90,120,107,SAGE);line(r,120,90,120,107,SAGE);line(r,188,90,120,107,SAGE);r(90,107,60,22,INK);txt(r,"FILTER",101,115,1,BG);
 }else if(v->page==AN_CLOCK){
  for(int j=0;j<4;j++){int xx=30+j*51;r(xx,90,26,26,SAGE);if((v->ms/((uint32_t)60000/d->bpm))%4==(uint32_t)j)r(xx+4,94,18,18,RED);}
 }else if(v->page==AN_ARP||v->page==AN_ARP2){
  for(int j=0;j<8;j++){int x=24+j*24;r(x,78,1,55,SAGE);int n=d->p.arpmode==1?7-j:d->p.arpmode==2?(j<4?j:7-j)*2:d->p.arpmode==3?(j*5+3)%8:j;
   r(x+2,126-n*6,3+d->p.arpgate*18/100,5,v->arp&&((v->arpstep+7)%8)==(unsigned)j?RED:INK);}
  txt(r,v->arp?"RUN":"OFF",10,70,1,RED);
 }else if(v->page==AN_FILTER){
  int cutoff=24+d->p.color*170/100;
  for(int j=0;j<190;j++){int x=24+j,dy=x-cutoff,y=80;int dd=dy<0?-dy:dy;
   switch(d->p.filter){case 0:y=80+(dy>0?dy*45/190:0);break;case 1:y=80+(dy<0?-dy*45/190:0);break;case 2:y=80+dd*45/190;break;default:y=126-dd*45/190;break;}
   if(dd<15)y-=d->p.resonance*(15-dd)/100;
   r(x,y,2,2,RED);}
 }else if(v->page==AN_MATRIX1||v->page==AN_MATRIX2){r(24,88,72,33,INK);r(144,88,72,33,INK);txt(r,"SOURCE",41,101,1,BG);txt(r,"TARGET",161,101,1,BG);line(r,96,104,144,104,RED);line(r,138,98,144,104,RED);line(r,138,110,144,104,RED);}
 else if(v->page==AN_FAVORITES){txt(r,"FAVORITE SLOT",45,80,2,INK);number(b,v->fav+1);txt(r,b,114,101,2,RED);txt(r,"PLAY RECALL  SAVE ASSIGN",48,126,1,INK);}
 else if(v->page==AN_SAVEAS){txt(r,"COPY PARAMETERS",30,80,2,INK);txt(r,an_families[v->savebank],40,108,1,INK);number(b,v->saveslot+1);txt(r,b,141,108,2,RED);txt(r,"SAVE TO CONFIRM",74,129,1,INK);}
 else if(v->page==AN_SYSTEM){txt(r,"HOST TEST BUILD",30,80,2,INK);txt(r,"CPU NOT MEASURED",70,108,1,RED);txt(r,"44.1 KHZ   FIXED DSP",62,124,1,INK);}
 else if(v->page==AN_VERB){
  for(int j=0;j<170;j++){int t=j%18;int a=(170-j)/7;int y=((t<9?t:18-t)-4)*a/6;r(35+j,104+y,2,2,d->p.verb?RED:SAGE);}
  txt(r,an_verbs[d->p.verb],93,124,1,INK);
 }else{
  for(int j=0;j<180;j++){int y=((j*37+j*j*3)%37)-18;r(30+j,105+y,2,2,hot?RED:INK);}
 }
 if(full){r(9,143,222,1,SAGE);
 if(v->page==AN_FAVORITES||v->page==AN_SAVEAS){txt(r,"SELECT / ALGORITHM",66,160,1,INK);txt(r,"CHOOSE DESTINATION",57,181,1,INK);}else for(int k=0;k<4;k++){
  int x=10+(k%2)*115,y=152+(k/2)*32;
  txt(r,an_param_name(v->page,k,e),x,y,1,INK);an_param_text(d,v->page,k,b);
  int z=len(b)>9?1:2;txt(r,b,x,y+11,z,INK);
 }
 r(0,221,240,19,INK);txt(r,v->latch?"LATCH":v->arp?"ARP":v->bank==2?"HOLD/REL":d->p.oneshot?"ONE SHOT":"GATE",8,226,1,BG);
 txt(r,d->tape&&d->p.echo_type?"ECHO":"ECHO OFF",80,226,1,d->tape?BG:SAGE);
 if(d->p.verb)txt(r,an_verbs[d->p.verb],140,226,1,BG);}
 int lev=d->level*23/24500;if(lev>23)lev=23;r(209,228,23,4,SAGE);if(lev>0)r(209,228,lev,4,RED);
}

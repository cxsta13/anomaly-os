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
 if(ch=='%'){r(x,y,2*z,2*z,c);r(x+3*z,y+5*z,2*z,2*z,c);for(int j=0;j<5;j++)r(x+(4-j)*z,y+(j+1)*z,z,z,c);}
 x+=6*z;
 }
}
static void number(char *b,int n){char t[8];int i=0,j=0;if(n<0){b[j++]='-';n=-n;}do{t[i++]=(char)('0'+n%10);n/=10;}while(n&&i<7);while(i)b[j++]=t[--i];b[j]=0;}
static void labnum(AnRect r,int x,int y,const char*name,int value,int max,int percent){char b[12];txt(r,name,x,y,1,INK);number(b,value);int n=len(b);if(percent){b[n++]='%';b[n]=0;}txt(r,b,x,y+12,2,INK);r(x,y+28,49,3,SAGE);int fill=max?value*49/max:0;if(fill<0)fill=0;if(fill>49)fill=49;r(x,y+28,fill,3,RED);}
static const char *const sprites[6][13]={
 {"      ######      ","     ########     ","    ##******##    ","    #********#    ","    #**..****#    ","    #**..****#    ","    #********#    ","    ##########    ","   ############   ","   #++++++++++#   ","  ##############  ","  ##############  ",0},
 {"                  ","   ########       ","  ##++++++#####   ","  #++++++++###    ","  ##########      ","      ###         ","     ####         ","    ####          ","   ####           ","   ###            ",0},
 {"      ########      ","     ##++++++##     ","    ##+..+++++##    ","   ##++++++++++##   ","  ################  "," ##++++++++++++++## ","##*++*++*++*++*++*##","####################","  ################  ","    ############    ",0},
 {"              ##   ","            ##     ","          ##       ","        ##         ","  ################ ","  #+++++++++++*++# ","  #++#####++++*++# ","  #++#####+++++++# ","  #++.....+++++++# ","  #++#####+++##### ","  #++.....+++##### ","  ################ ",0},
 {"         ##         ","        ####        ","       ######       ","      ########      ","     ###++++###     ","    ###++++++###    ","   ###++..++++###   ","  ###+++..+++++###  ","  ##++++..++++++##  ","  ##++++++++++++##  ","   ###++++++++###   ","    ############    ","      ########      "},
 {"                  ","      ######      ","    ##########    ","   ############   ","  ##############  ","  ##############  ","  ##############  ","  ##############  ","   ############   ","    ##########    ","      ######      ",0}};
static void sprite(AnRect r,int mode,int x,int y,int scale){for(int j=0;j<13&&sprites[mode][j];j++){const char*s=sprites[mode][j];for(int i=0;s[i];i++){uint16_t c=s[i]=='#'?INK:s[i]=='+'?SAGE:s[i]=='*'?RED:BG;if(s[i]!=' ')r(x+i*scale,y+j*scale,scale,scale,c);}}}
void an_draw(AnRect r,const AnView*v,int full){
 const AnDSP*d=v->dsp;int e=d->engine;int hot=d->active||d->level>150;int phase=(v->ms/80)%8;int bob=hot?(phase<4?phase:7-phase)*2:0;char b[12];
 if(full){r(0,0,240,240,BG);txt(r,"ANOMALY",10,10,2,INK);r(10,28,220,1,SAGE);}
 r(192,7,39,18,BG);txt(r,"FX",192,11,1,INK);number(b,v->slot+1);txt(r,b,210,11,1,RED);
 r(8,33,224,119,BG);
 for(int i=0;i<20;i++)r(13+(i*71+17)%214,39+(i*37+4)%103,i%5==0?2:1,i%5==0?2:1,hot&&i%7==0?RED:SAGE);
 if(e==0){sprite(r,0,84,66+bob,4);for(int j=0;j<3;j++){int ext=j*9+(hot?phase:0);r(70-ext,79+j*7,3,8,hot?RED:SAGE);r(167+ext,79+j*7,3,8,hot?RED:SAGE);}}
 if(e==1){sprite(r,1,54,70,5);for(int j=0;j<4;j++)r(132+j*19+(hot?phase:0),85+j%2*3,hot?11:5,hot?4:2,hot?RED:SAGE);}
 if(e==2){sprite(r,2,70,66+bob,5);for(int j=0;j<4;j++){int off=j*5+(hot?phase:0);r(105-off,117+j*5,3,3,SAGE);r(134+off,117+j*5,3,3,hot?RED:SAGE);}}
 if(e==3){sprite(r,3,79,70,4);for(int j=0;j<4;j++)r(139+j*12,67-j*4,2,8,hot?RED:SAGE);}
 if(e==4){sprite(r,4,80,65+bob,4);for(int j=0;j<4;j++){r(101-j*7,122+j*3,3,3,hot?RED:SAGE);r(137+j*7,122+j*3,3,3,RED);}}
 if(e==5){for(int k=0;k<4;k++){int w=96+k*14,h=25+k*12;int x=120-w/2,y=94-h/2;for(int j=0;j<10;j++){r(x+j*w/10,y+j%2,6,2,k==1?RED:SAGE);r(x+j*w/10,y+h-j%2,6,2,k==1?RED:SAGE);}}sprite(r,5,84,70,4);}
 if(v->mods&AN_CHAOS){for(int j=0;j<3;j++)r(16+(phase*29+j*43)%190,49+j*27,8+j*2,2,RED);}
 r(0,151,240,26,BG);int w=len(v->name)*12;txt(r,v->name,(240-w)/2,156,2,INK);r(10,177,220,1,SAGE);
 r(0,180,240,43,BG);
 labnum(r,10,184,"PITCH",d->p.pitch,48,0);
 char rate[12];number(rate,d->p.motion/10);int rl=len(rate);rate[rl++]='.';rate[rl++]=(char)('0'+d->p.motion%10);rate[rl]=0;txt(r,"MOTION",66,184,1,INK);txt(r,rate,66,196,2,INK);r(66,212,49,3,SAGE);r(66,212,d->p.motion*49/300,3,RED);
 labnum(r,122,184,"DEPTH",d->p.depth,100,1);labnum(r,178,184,"COLOR",d->p.color,100,1);
 r(0,225,240,15,INK);txt(r,v->tape?"ECHO":"OFF",8,229,1,BG);number(b,d->p.time);txt(r,b,40,229,1,BG);txt(r,"MS",40+len(b)*6,229,1,BG);txt(r,v->latch?"LATCH":"",105,229,1,v->latch?RED:BG);txt(r,"FB",177,229,1,BG);number(b,d->p.feedback);txt(r,b,195,229,1,BG);txt(r,"%",195+len(b)*6,229,1,BG);
}

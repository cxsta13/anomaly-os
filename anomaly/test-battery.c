#include "internal.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
static int raw,usb,reads;
static int adc(int *power){reads++;*power=usb;return raw;}
static void tap(int b){h1_button(b,1);h1_button(b,0);}
static void check(int value,int power,const char *expected){
 raw=value;usb=power;tap(H1_BTN_HOME);
 assert(h1_page()==PG_HOME);
 assert(!strcmp(h1_toast_now(),expected));
}
int main(void){
 h1_init(44100);
 for(int i=0;i<10;i++)h1_frame(i*20);
 h1_battery_source(adc);
 tap(H1_BTN_SEL);
 check(0,0,"BAT --");check(0,1,"BAT -- USB");
 check(450,0,"BAT 0%");check(531,0,"BAT 25%");
 check(561,1,"BAT 50% USB");check(591,0,"BAT 75%");
 check(680,1,"BAT 100% USB");
 for(int i=10;i<110;i++)h1_frame(i*20);
 assert(!strcmp(h1_toast_now(),"BAT 100% USB"));
 for(int i=110;i<150;i++)h1_frame(i*20);
 assert(!*h1_toast_now());
 h1_button(H1_BTN_HOME,1);
 for(int i=150;i<195;i++)h1_frame(i*20);
 h1_button(H1_BTN_HOME,0);
 assert(reads==7 && !strcmp(h1_toast_now(),"HUSH"));
 puts("HOME percentage, USB, unavailable, timeout and long press PASS");
}

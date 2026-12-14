/*
 * ANOMALY host bridge, independently implemented against the published
 * RFM1 v1 / fm1core ABI6 data interface. Hardware DSP/UI are in dsp.c/ui.c.
 * The host-only LCD, flash image, and allocation arena are not part of the
 * embedded RAM budget. No borrowed firmware implementation is included.
 */
#include <stdint.h>
#include <stddef.h>
#include "dsp.h"
#include "ui.h"
#include "arp.h"
#ifndef AN_SOURCE
#define AN_SOURCE "https://github.com/cxsta13/anomaly-os"
#endif
#define AN_VERSION "0.3.0"
#define AN_LICENSE "LicenseRef-Individual-Prototype"
#if defined(__wasm__)
#define EXPORT __attribute__((visibility("default"),used))
#else
#define EXPORT
#endif
typedef struct {
 volatile uint32_t keys,buttons,keys_tap,buttons_tap;
 volatile int32_t enc[7],master;
 volatile uint8_t key_vel[27],key_lean[27];
 uint8_t led[11][4],led_play_green;
 uint16_t lcd[57600];
 volatile uint32_t lcd_writes;
 uint8_t btn_id[14],enc_id[7];int8_t enc_dir[7];uint8_t ready;
} Panel;
typedef struct {
 uint32_t abi_version;const char *id,*name,*version,*source_url,*family,*license,*gated;
 uint32_t flash_size;const char *button_names[14];const void *params;uint32_t nparams;Panel *panel;const int8_t *keymap;
 /* The native descriptor reserves 20 function-pointer slots. RFM1 hosts
    call the flat exports rather than dereferencing these entries. */
 void (*entry[20])(void);const char *credits;
} Descriptor;
static Panel panel;
static AnDSP dsp;
static uint8_t flash[1048576]; /* host-only emulated persistence */
static uint32_t dirty,last_frame,now,prev_keys,prev_buttons,midi_keys,prev_master,midi_taps;
static int slot,bank,page,latch,held_key=-1,button_play,screen_dirty;
static uint32_t epoch=1,tap_time,clock_time,clock_sum; static unsigned clock_count;
static AnParams patches[AN_ENGINE_COUNT];
static AnArp arp;
static AnParams arp_cfg;
static uint32_t btn_start[14],long_fired,held_notes,blocked_keys,last_evolve;
static uint8_t favorites[2][6],last_bank[2],last_slot[2];
static int midi_pressure,octave,fav_index,save_bank,save_slot,evolve,synth;
static uint16_t black_mods;
static uint8_t staged;
static const uint8_t button_ids[14]={2,3,4,5,6,7,8,9,10,11,12,13,0,1};
static const uint8_t encoder_ids[7]={0,1,6,2,3,4,5};
static const int8_t keymap[66]={
 -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
 5,11,4,10,3,9,2,8,-1,-1,-1,
 34,35,36,37,38,40,39,13,7,6,12,
 23,24,25,26,27,28,29,30,31,32,33,
 0,1,15,14,17,16,19,18,20,21,22,
 -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1
};
static const int8_t keyboard[27]={0,-1,1,-2,2,-3,3,4,-4,5,-5,6,7,-6,8,-7,9,-8,10,11,-9,12,-10,13,14,-11,15};
static const char *const buttons[14]={"FX MENU","FAMILY","ADSR","LFO/MATRIX","OSC/FILTER","TAP/CLOCK","HOME/PANIC","SAVE","ARP","MUTATE","TRIGGER","SFX/SYNTH","OCT -","OCT +"};
static const char *const note_names[27]={"F","F#","G","G#","A","A#","B","C","C#","D","D#","E","F","F#","G","G#","A","A#","B","C","C#","D","D#","E","F","F#","G"};
static const uint8_t white_key[16]={0,2,4,6,7,9,11,12,14,16,18,19,21,23,24,26};
static int bound(int x,int lo,int hi){return x<lo?lo:x>hi?hi:x;}
static void copy(void *dst,const void*src,uint32_t n){uint8_t*d=dst;const uint8_t*s=src;for(uint32_t i=0;i<n;i++)d[i]=s[i];}
static void fill(void*dst,uint8_t v,uint32_t n){uint8_t*d=dst;for(uint32_t i=0;i<n;i++)d[i]=v;}
/* Freestanding compiler may lower struct copies or fixed fills to libc names. */
#if defined(__wasm__)
void *memcpy(void*d,const void*s,size_t n){copy(d,s,(uint32_t)n);return d;}
void *memset(void*d,int c,size_t n){fill(d,(uint8_t)c,(uint32_t)n);return d;}
#endif
static void rectangle(int x,int y,int w,int h,uint16_t rgb){
 if(x<0){w+=x;x=0;}if(y<0){h+=y;y=0;}
 if(x+w>240)w=240-x;
 if(y+h>240)h=240-y;
 if(w<=0||h<=0)return;
 uint16_t be=(uint16_t)((rgb>>8)|(rgb<<8));
 for(int j=y;j<y+h;j++){uint16_t *p=panel.lcd+j*240+x;for(int i=0;i<w;i++)p[i]=be;}
}
static void changed(void){screen_dirty=1;epoch++;}
static void draw(int full){
 AnView view={&dsp,an_names[dsp.engine],slot,latch,dsp.tape,dsp.mods,now,page,bank,arp.enabled,arp.step,octave,fav_index,save_bank,save_slot,evolve};an_draw(rectangle,&view,full);
 panel.lcd_writes++;screen_dirty=0;last_frame=now;
}
static void led(int id,uint8_t value){for(int r=1;r<=4;r++)for(int c=0;c<11;c++)if(keymap[r*11+c]==id)panel.led[c][r-1]=value;}
static void lights(void){
 fill(panel.led,0,sizeof(panel.led));
 if(!synth){led(14+white_key[bank],90);led(14+white_key[8+slot],dsp.active?255:70);led(14+white_key[14],latch?255:0);led(14+white_key[15],dsp.anomaly>1000?255:0);}
 else for(int k=0;k<27;k++)if(held_notes&(1u<<k))led(14+k,180);
 led(button_ids[0],page>=AN_ECHO&&page<=AN_DIRT?96:0);led(button_ids[8],arp.enabled?200:0);led(button_ids[11],synth?255:30);led(button_ids[9],evolve?180:0);
 panel.led_play_green=dsp.active?255:0;
}
static void set_page(int p){page=p;changed();}
static void load_slot(int v,int b){
 v=bound(v,0,5);b=bound(b,synth?8:0,synth?10:7);
 int e=b*6+v;if(e!=dsp.engine){patches[dsp.engine]=dsp.p;dsp.engine=(uint8_t)e;dsp.p=patches[e];}
 slot=v;bank=b;last_slot[synth]=(uint8_t)v;last_bank[synth]=(uint8_t)b;changed();
}
static void play_slot(int v,int vel){
 int same=(slot==v);load_slot(v,bank);
 if(latch&&same&&dsp.active&&dsp.gate&&!arp.enabled)an_release(&dsp);
 else an_trigger(&dsp,dsp.engine,vel);
 screen_dirty=1;
}
static void tap(void){
 uint32_t dt=now-tap_time;if(tap_time&&dt>=250&&dt<=1500)dsp.bpm=(uint16_t)bound((int)(60000u/dt),40,240);
 tap_time=now;screen_dirty=1;
}
static void toggle_latch(void){
 latch=!latch;arp.latch=(uint8_t)latch;if(!latch){ar_clear(&arp);if(held_key<0&&!button_play)an_release(&dsp);}screen_dirty=1;
}
static void panic(void){an_panic(&dsp);ar_clear(&arp);latch=arp.latch=0;held_key=-1;held_notes=0;button_play=0;evolve=0;screen_dirty=1;}
static void switch_mode(void){
 an_release(&dsp);ar_clear(&arp);arp.enabled=0;latch=arp.latch=0;held_key=-1;held_notes=0;evolve=0;dsp.anomaly_target=0;
 blocked_keys=panel.keys|midi_keys;synth=!synth;load_slot(last_slot[synth],last_bank[synth]);dsp.note=57;set_page(AN_MAIN);
}
static void toggle_arp(void){
 arp.enabled=!arp.enabled;ar_clear(&arp);arp_cfg=dsp.p;
 if(!arp.enabled)an_release(&dsp);
 else {for(int k=0;k<27;k++)if(held_notes&(1u<<k))ar_add(&arp,synth?bound(53+k+octave*12,0,127):keyboard[k]-8,panel.key_vel[k]?panel.key_vel[k]:110);}
 set_page(AN_ARP);
}
static void select_family(int b){if(b==bank)return;an_release(&dsp);ar_clear(&arp);held_key=-1;held_notes=0;load_slot(0,b);set_page(AN_MAIN);}
static void note_on(int note,int vel){dsp.note=(int16_t)bound(note,0,127);an_trigger(&dsp,dsp.engine,vel);}
static void arp_event(void){
 int n=0,v=0,r=ar_sample(&arp,&arp_cfg,dsp.bpm,synth,&n,&v);
 if(r<0){an_release(&dsp);return;}if(!r)return;
 if(synth)note_on(n,v);else {load_slot(n,bank);an_trigger(&dsp,dsp.engine,v);}
}
static int perf_assignment(int b){static const int fixed[7]={0,1,2,3,5,4,6};if(b<7)return fixed[b];switch(b){case 7:return dsp.p.perf1;case 8:return dsp.p.perf2;case 9:return dsp.p.perf3;default:return dsp.p.perf4;}}
/* Versioned persistence. Old 0.2 files are left intact until explicit SAVE. */
typedef struct {uint32_t magic;AnParams params[AN_ENGINE_COUNT];uint8_t fav[2][6];uint16_t bpm;uint8_t engine,master,tape,check;} Saved;
static uint8_t checksum(const uint8_t*p,uint32_t n){uint8_t a=0;while(n--)a=(uint8_t)(a+*p++);return a;}
static void save(void){
 Saved s;fill(&s,0,sizeof s);s.magic=0x414e3033u;patches[dsp.engine]=dsp.p;copy(s.params,patches,sizeof patches);copy(s.fav,favorites,sizeof favorites);s.engine=dsp.engine;s.bpm=dsp.bpm;s.master=dsp.master;s.tape=dsp.tape;s.check=checksum((const uint8_t*)&s,(uint32_t)offsetof(Saved,check));
 copy(flash,&s,sizeof s);dirty++;screen_dirty=1;
}
static void restore(void){
 Saved s;copy(&s,flash,sizeof s);
 if(s.magic!=0x414e3033u||s.check!=checksum((const uint8_t*)&s,(uint32_t)offsetof(Saved,check))||s.engine>=AN_ENGINE_COUNT)return;
 copy(patches,s.params,sizeof patches);for(int i=0;i<AN_ENGINE_COUNT;i++)an_sanitize(&patches[i]);
 copy(favorites,s.fav,sizeof favorites);for(int i=0;i<2;i++)for(int j=0;j<6;j++)if(favorites[i][j]<(i?48:0)||favorites[i][j]>=(i?66:48))favorites[i][j]=(uint8_t)(i*48+j);
 slot=s.engine%6;bank=s.engine/6;synth=bank>=8;last_slot[synth]=(uint8_t)slot;last_bank[synth]=(uint8_t)bank;dsp.engine=s.engine;dsp.p=patches[s.engine];dsp.bpm=(uint16_t)bound(s.bpm,40,240);dsp.master=(uint8_t)bound(s.master,0,100);dsp.tape=s.tape?1:0;
}
static void do_button(int i,int longpress){
 switch(i){
 case 0: if(longpress)set_page(page==AN_PERF?AN_INSERT:AN_PERF);else set_page(page==AN_ECHO?AN_TAPE:page==AN_TAPE?AN_VERB:page==AN_VERB?AN_INSERT:page==AN_INSERT?AN_DIRT:AN_ECHO);break;
 case 1:if(longpress){fav_index=0;set_page(AN_FAVORITES);}else select_family(bank==(synth?10:7)?(synth?8:0):bank+1);break;
 case 2:set_page(longpress?AN_MODENV:page==AN_ENV?AN_MODENV:AN_ENV);break;
 case 3:if(longpress)set_page(page==AN_MATRIX1?AN_MATRIX2:AN_MATRIX1);else set_page(page==AN_LFO1?AN_LFO2:page==AN_LFO2?AN_CLOCK:AN_LFO1);break;
 case 4:set_page(longpress||page==AN_OSC?AN_FILTER:AN_OSC);break;
 case 5:if(longpress)set_page(page==AN_CLOCK?AN_SYSTEM:AN_CLOCK);else tap();break;
 case 6:if(longpress)panic();set_page(AN_MAIN);break;
 case 7:
  if(longpress){save_bank=bank;save_slot=slot;set_page(AN_SAVEAS);}
  else if(page==AN_SAVEAS){AnParams p=dsp.p;load_slot(save_slot,save_bank);dsp.p=p;save();set_page(AN_MAIN);}
  else if(page==AN_FAVORITES){favorites[synth][fav_index]=dsp.engine;save();}
  else save();
  break;
 case 8:if(longpress)set_page(page==AN_ARP2?AN_ARP:AN_ARP2);else toggle_arp();break;
 case 9:if(longpress){dsp.p=an_presets[dsp.engine];an_mutate(&dsp.p,&dsp.rng,1);evolve=0;}else if(panel.buttons&(1u<<button_ids[1])){evolve=!evolve;last_evolve=now;}else an_mutate(&dsp.p,&dsp.rng,0);screen_dirty=1;break;
 case 10:if(longpress)toggle_latch();break;
 case 11:if(!longpress)switch_mode();break;
 case 12:case 13:if(!longpress){int step=i==12?-1:1;if(synth){octave=bound(octave+step,-3,3);ar_clear(&arp);an_release(&dsp);held_notes=0;held_key=-1;}else dsp.p.pitch=(int16_t)bound(step<0?dsp.p.pitch/2:dsp.p.pitch*2,40,3500);screen_dirty=1;}break;
 default:break;
 }
}
static void inputs(void){
 uint32_t held=panel.keys|midi_keys;blocked_keys&=held;held&=~blocked_keys;
 uint32_t keys=(held|panel.keys_tap|midi_taps)&~blocked_keys;panel.keys_tap=0;midi_taps=0;
 uint32_t down=keys&~prev_keys,up=prev_keys&~keys;prev_keys=keys;
 uint32_t bs=panel.buttons|panel.buttons_tap;panel.buttons_tap=0;
 uint32_t bd=bs&~prev_buttons,bu=prev_buttons&~bs;prev_buttons=bs;
 #define B(n) (1u<<button_ids[(n)])
 black_mods=0;
 if(!synth){for(int k=0;k<27;k++)if(keyboard[k]<0&&(keys&(1u<<k)))black_mods|=an_perfmasks[perf_assignment(-1-keyboard[k])];}
 if(bs&B(12)&&long_fired&B(12))black_mods|=AN_PITCH_DOWN;
 if(bs&B(13)&&long_fired&B(13))black_mods|=AN_PITCH_UP;
 dsp.mods=black_mods;
 dsp.anomaly_target=(int16_t)(((!synth&&(keys&(1u<<white_key[15])))||(synth&&(bs&B(11))&&(long_fired&B(11))))?32767:0);
 for(int i=0;i<14;i++){
  uint32_t bit=B(i);
  if(bd&bit){btn_start[i]=now;long_fired&=~bit;
   if(i==10){button_play=1;if(page==AN_FAVORITES){int n=favorites[synth][fav_index];load_slot(n%6,n/6);set_page(AN_MAIN);}if(arp.enabled){ar_add(&arp,synth?57+octave*12:slot,110);}else if(synth)note_on(57+octave*12,110);else play_slot(slot,110);}
  }
  if((bs&bit)&&!(long_fired&bit)&&now-btn_start[i]>=450){long_fired|=bit;do_button(i,1);}
  if(bu&bit){if(i==10){button_play=0;if(arp.enabled)ar_remove(&arp,synth?57+octave*12:slot);else if(!latch&&held_key<0)an_release(&dsp);}
   else if(!(long_fired&bit))do_button(i,0);
   long_fired&=~bit;
  }
 }
 if(evolve&&now-last_evolve>=600){last_evolve=now;an_mutate(&dsp.p,&dsp.rng,0);screen_dirty=1;}
 /* Family selection before triggers, allowing two-handed simultaneous hits. */
 if(!synth)for(int k=0;k<27;k++)if(down&(1u<<k)){int w=keyboard[k];if(w>=0&&w<8)select_family(w);else if(w==14)toggle_latch();}
 for(int k=0;k<27;k++)if(down&(1u<<k)){
  int w=keyboard[k];if(synth||(w>=8&&w<=13)){
   int vel=panel.key_vel[k]?panel.key_vel[k]:110;
   held_notes|=1u<<k;held_key=k;
   int n=synth?bound(53+k+octave*12,0,127):w-8;
   if(arp.enabled){ar_add(&arp,n,vel);}else if(synth)note_on(n,vel);else play_slot(n,vel);
  }
 }
 for(int k=0;k<27;k++)if(up&(1u<<k)){
  if(held_notes&(1u<<k)){held_notes&=~(1u<<k);int n=synth?bound(53+k+octave*12,0,127):keyboard[k]-8;if(arp.enabled)ar_remove(&arp,n);}
 }
 if(held_key>=0&&(up&(1u<<held_key))){
  held_key=-1;
  if(!latch&&!button_play&&!arp.enabled){int next=-1;for(int k=0;k<27;k++)if(held_notes&(1u<<k))next=k;
   if(next>=0){held_key=next;if(synth)note_on(53+next+octave*12,110);else play_slot(keyboard[next]-8,110);}else an_release(&dsp);
  }
 }
 dsp.pressure=(int16_t)(held_key>=0?bound(panel.key_lean[held_key],0,127):midi_pressure);
 for(int k=0;k<7;k++){
  int delta=panel.enc[encoder_ids[k]];panel.enc[encoder_ids[k]]=0;delta=bound(delta,-100,100);if(!delta)continue;screen_dirty=1;
  if(page==AN_FAVORITES&&k==0){fav_index=bound(fav_index+delta,0,5);}
  else if(page==AN_SAVEAS&&k==0)save_bank=bound(save_bank+delta,synth?8:0,synth?10:7);
  else if(page==AN_SAVEAS&&k==1)save_slot=bound(save_slot+delta,0,5);
  else if(k==0)select_family(bound(bank+delta,synth?8:0,synth?10:7));
  else if(k==1){an_release(&dsp);load_slot(bound(slot+delta,0,5),bank);}
  else if(k==2)dsp.bpm=(uint16_t)bound(dsp.bpm+delta,40,240);
  else if(page==AN_SAVEAS){if(k==3)save_bank=bound(save_bank+delta,synth?8:0,synth?10:7);if(k==4)save_slot=bound(save_slot+delta,0,5);}
  else if(page==AN_FAVORITES){if(k==3){fav_index=bound(fav_index+delta,0,5);}}
  else {an_edit(&dsp,page,k-3,delta);if(page==AN_ARP||page==AN_ARP2)arp_cfg=dsp.p;if(page==AN_PERF)epoch++;}
 }
 uint32_t m=(uint32_t)bound(panel.master,0,1023);if(m!=prev_master){prev_master=m;dsp.master=(uint8_t)(m*100/1023);screen_dirty=1;}
 #undef B
}
EXPORT uint32_t rfm1_version(void){return 1;}
/* No imported functions; the host's ABI functions are flat exports. */
EXPORT void rfm1_options(uint32_t path,int no_flash,int save_on_exit,int headless){(void)path;(void)no_flash;(void)save_on_exit;(void)headless;}
EXPORT int rfm1_boot_options(int fail,uint32_t reason,int stage){(void)fail;(void)reason;(void)stage;return 1;}
EXPORT void rfm1_init(int demo){
 (void)demo;an_init(&dsp);copy(patches,an_presets,sizeof patches);slot=bank=page=latch=button_play=synth=midi_pressure=octave=evolve=fav_index=save_bank=save_slot=0;held_key=-1;held_notes=blocked_keys=long_fired=last_evolve=0;ar_init(&arp);arp_cfg=dsp.p;last_bank[0]=0;last_bank[1]=8;last_slot[0]=last_slot[1]=0;for(int i=0;i<2;i++)for(int j=0;j<6;j++)favorites[i][j]=(uint8_t)(i*48+j);prev_keys=prev_buttons=midi_keys=midi_taps=now=last_frame=tap_time=clock_time=clock_sum=clock_count=0;screen_dirty=1;epoch++;
 if(!staged)fill(flash,255,sizeof(flash));
 restore();
 copy(panel.btn_id,button_ids,14);copy(panel.enc_id,encoder_ids,7);for(int i=0;i<7;i++)panel.enc_dir[i]=1;
 panel.keys=panel.buttons=panel.keys_tap=panel.buttons_tap=0;for(int i=0;i<7;i++)panel.enc[i]=0;
 panel.master=(int32_t)dsp.master*1023/100;prev_master=(uint32_t)panel.master;panel.ready=1;lights();draw(1);
}
EXPORT void rfm1_tick(uint32_t ms){now=ms;inputs();}
EXPORT void rfm1_frame(void){inputs();lights();if(screen_dirty||((dsp.active||dsp.level>150)&&now-last_frame>=80))draw(screen_dirty);}
EXPORT void rfm1_idle(void){/* the tick owns input edges */ }
EXPORT void rfm1_audio(uint32_t out,uint32_t frames){
 if(!out)return;
 int16_t*b=(int16_t*)(uintptr_t)out;
 if(!arp.enabled){an_audio(&dsp,b,frames);return;}
 for(uint32_t i=0;i<frames;i++){arp_event();an_audio(&dsp,b+2*i,1);}
}
EXPORT int rfm1_midi_in(uint32_t pkt){
 uint8_t st=(uint8_t)(pkt>>8),note=(uint8_t)(pkt>>16),vel=(uint8_t)(pkt>>24);
 if((st&0xf0)==0x90||(st&0xf0)==0x80){int k=(int)note-53;if(k>=0&&k<27){uint32_t bit=1u<<k;if((st&0xf0)==0x90&&vel){midi_keys|=bit;panel.key_vel[k]=vel;midi_taps|=bit;}else midi_keys&=~bit;}else if(synth){if((st&0xf0)==0x90&&vel){if(arp.enabled)ar_add(&arp,note,vel);else note_on(note,vel);}else {if(arp.enabled)ar_remove(&arp,note);else if(dsp.note==note&&!latch)an_release(&dsp);}}}
 if(st==0xf8){uint32_t dt=now-clock_time;if(clock_time&&dt>=5&&dt<=80){clock_sum+=dt;if(++clock_count>=24){dsp.bpm=(uint16_t)bound((int)((60000u+clock_sum/2)/clock_sum),40,240);clock_count=clock_sum=0;screen_dirty=1;}}else clock_count=clock_sum=0;clock_time=now;}
 if((st&0xf0)==0xb0&&(note==120||note==123)){midi_keys=0;panic();}
 if(synth&&(st&0xf0)==0xd0)midi_pressure=note;
 if(st==0xfa){arp.next=arp.step=0;arp.position=0;}if(st==0xfc){ar_clear(&arp);an_release(&dsp);}

 return 1;
}
EXPORT int rfm1_midi_out_take(uint32_t out){(void)out;return 0;}
EXPORT int rfm1_halted(void){return 0;}
EXPORT void rfm1_shutdown(void){an_panic(&dsp);}
EXPORT int rfm1_flash_stage(uint32_t bytes,uint32_t n){fill(flash,255,sizeof(flash));if(bytes&&n)copy(flash,(const void*)(uintptr_t)bytes,n>sizeof(flash)?sizeof(flash):n);staged=1;dirty=0;return 1;}
EXPORT uint32_t rfm1_flash(void){return (uint32_t)(uintptr_t)flash;}
EXPORT uint32_t rfm1_flash_dirty(void){return dirty;}
EXPORT int rfm1_flash_sync(void){return 1;}
EXPORT void rfm1_stats(uint32_t shed,uint32_t cpu){if(shed)*(uint32_t*)(uintptr_t)shed=0;if(cpu)*(uint32_t*)(uintptr_t)cpu=0;}
EXPORT void rfm1_ui_info(uint32_t buf,uint32_t n){if(buf&&n)*(char*)(uintptr_t)buf=0;}
EXPORT uint32_t rfm1_labels_epoch(void){return epoch;}
EXPORT uint32_t rfm1_label(int which){
 const char*s=0;
 if(which>=0&&which<8){if(which==0)s=page==AN_FAVORITES?"FAVORITE":"FAMILY";else if(which==1)s="TIMBRE";else if(which==2)s="BPM";else if(which==7)s="MASTER";else if(page==AN_FAVORITES)s=which==3?"FAVORITE":"--";else if(page==AN_SAVEAS)s=which==3?"DEST FAMILY":which==4?"DEST SLOT":"--";else s=an_param_name(page,which-3,dsp.engine);}
 else if(which>=8&&which<22)s=buttons[which-8];
 else if(which>=22&&which<38){int w=which-22;s=synth?note_names[white_key[w]]:w<8?an_families[w]:w<14?an_names[bank*6+w-8]:w==14?"HOLD":"ANOMALY";}
 else if(which>=38&&which<49){int b=which-38;if(synth){static const char*const names[11]={"F#","G#","A#","C#","D#","F#","G#","A#","C#","D#","F#"};s=names[b];}else s=an_perfnames[perf_assignment(b)];}
 return (uint32_t)(uintptr_t)s;
}
static const Descriptor desc={
 6,"anomaly","ANOMALY OS",AN_VERSION,AN_SOURCE,"anomaly",AN_LICENSE,0,sizeof(flash),
 {"FX MENU","FAMILY","ADSR","LFO/MATRIX","OSC/FILTER","TAP/CLOCK","HOME/PANIC","SAVE","ARP","MUTATE","TRIGGER","SFX/SYNTH","OCT -","OCT +"},
 0,0,&panel,keymap,{0},"ANOMALY OS / Cxsta. Original procedural sound design and pixel art."
};
EXPORT uint32_t rfm1_get(uint32_t abi){return abi==6?(uint32_t)(uintptr_t)&desc:0;}
#define PO(f) offsetof(Panel,f)
#define CO(f) offsetof(Descriptor,f)
EXPORT int32_t rfm1_layout(int i){
 const int32_t values[]={sizeof(Panel),PO(keys),PO(buttons),PO(keys_tap),PO(buttons_tap),PO(enc),PO(master),PO(key_vel),PO(key_lean),PO(led),PO(led_play_green),PO(lcd),PO(lcd_writes),PO(btn_id),PO(enc_id),PO(enc_dir),PO(ready),sizeof(Descriptor),CO(abi_version),CO(id),CO(name),CO(version),CO(source_url),CO(family),CO(license),CO(gated),CO(flash_size),CO(button_names),CO(params),CO(nparams),CO(panel),CO(keymap),CO(entry),CO(credits)};
 return i>=0&&i<34?values[i]:-1;
}
#if defined(__wasm__)
_Static_assert(sizeof(Panel)==115384,"panel layout");
_Static_assert(sizeof(Descriptor)==192,"descriptor layout");
#endif
/* Host-only fixed, coalescing arena. Not part of embedded engine. */
#define ARENA_SIZE (2u*1024u*1024u)
static union {uint64_t align;uint8_t bytes[ARENA_SIZE];} arena;
typedef struct {uint32_t size,used;} Header;
static uint8_t arena_ready;
EXPORT uint32_t rfm1_alloc(uint32_t n){
 if(n>ARENA_SIZE-16)return 0;
 n=(n?n:1)+7u;n&=~7u;
 if(!arena_ready){Header*h=(Header*)arena.bytes;h->size=ARENA_SIZE-8;h->used=0;arena_ready=1;}
 uint32_t off=0;while(off+8<ARENA_SIZE){Header*h=(Header*)(arena.bytes+off);if(!h->used&&h->size>=n){if(h->size>=n+16){Header*next=(Header*)(arena.bytes+off+8+n);next->size=h->size-n-8;next->used=0;h->size=n;}h->used=1;return (uint32_t)(uintptr_t)(arena.bytes+off+8);}off+=h->size+8;}return 0;
}
EXPORT void rfm1_free(uint32_t ptr){
 if(!ptr||!arena_ready)return;
 uintptr_t p=(uintptr_t)ptr,begin=(uintptr_t)arena.bytes;
 if(p<begin+8||p>=begin+ARENA_SIZE)return;
 uint32_t off=0;while(off+8<ARENA_SIZE){Header*h=(Header*)(arena.bytes+off);if(begin+off+8==p){h->used=0;break;}off+=h->size+8;}
 off=0;while(off+8<ARENA_SIZE){Header*h=(Header*)(arena.bytes+off);uint32_t next=off+8+h->size;if(next+8>=ARENA_SIZE)break;Header*g=(Header*)(arena.bytes+next);if(!h->used&&!g->used){h->size+=8+g->size;continue;}off=next;}
}

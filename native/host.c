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
#define AN_VERSION "0.4.0"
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
static uint32_t dirty,last_frame,now,prev_keys,prev_buttons,prev_master;
static int slot,bank,page,latch,held_key=-1,button_play,screen_dirty,octave;
static uint32_t epoch=1,tap_time,clock_time,clock_sum; static unsigned clock_count;
static AnParams patches[AN_ENGINE_COUNT];
static AnArp arp;
static uint32_t btn_start[14],long_fired,held_notes,blocked_keys;
static int midi_pressure,arp_note=-1;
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
static const char *const buttons[14]={"FX RACK","SYNC","ADSR","LFO/MATRIX","OSC/FILTER","TAP/CLOCK","HOME/PANIC","SAVE","ARP","DIRT","TRIGGER","UNASSIGNED","OCT -","OCT +"};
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
 AnView view={&dsp,an_names[dsp.engine],slot,latch,dsp.tape,dsp.mods,now,page,bank,arp.enabled,arp.step,octave,0,0,0,0};an_draw(rectangle,&view,full);
 panel.lcd_writes++;screen_dirty=0;last_frame=now;
}
static void led(int id,uint8_t value){for(int r=1;r<=4;r++)for(int c=0;c<11;c++)if(keymap[r*11+c]==id)panel.led[c][r-1]=value;}
static void lights(void){
 fill(panel.led,0,sizeof(panel.led));
 for(int k=0;k<27;k++)if(held_notes&(1u<<k))led(14+k,180);
 led(button_ids[0],(page==AN_RACK||page==AN_COLORFX||page==AN_MOTIONFX||page==AN_DECAYFX||page==AN_ECHO||page==AN_TAPE||page==AN_VERB)?96:0);
 led(button_ids[8],arp.enabled?200:0);led(button_ids[9],dsp.mods&AN_DRIVE?255:0);
 panel.led_play_green=dsp.active?255:0;
}
static void set_page(int p){page=p;changed();}
static void panic(void){an_panic(&dsp);ar_clear(&arp);latch=arp.latch=0;held_key=-1;held_notes=0;button_play=0;arp_note=-1;blocked_keys=panel.keys;screen_dirty=1;}
static void load_slot(int v,int b){
 b=bound(b,0,3);v=bound(v,0,an_count(b)-1);
 int e=an_first(b)+v;
 if(e!=dsp.engine){patches[dsp.engine]=dsp.p;panic();dsp.engine=(uint8_t)e;dsp.p=patches[e];if(b!=3)arp.enabled=0;}
 slot=v;bank=b;changed();
}
static void tap(void){
 uint32_t dt=now-tap_time;if(tap_time&&dt>=250&&dt<=1500)dsp.bpm=(uint16_t)bound((int)(60000u/dt),40,240);
 tap_time=now;screen_dirty=1;
}
static int key_note(int k){return bound(53+k+octave*12,0,127);}
static void note_on(int note,int vel){
 if(arp.enabled&&bank==3)ar_add(&arp,note,vel);else an_note_on(&dsp,note,vel);
}
static void note_off(int note){
 if(arp.enabled&&bank==3)ar_remove(&arp,note);else if(!latch||bank==2)an_note_off(&dsp,note);
}
static void toggle_latch(void){
 if(bank==2)return;
 latch=!latch;arp.latch=(uint8_t)latch;if(!latch){ar_clear(&arp);an_all_off(&dsp);}screen_dirty=1;
}
static void toggle_arp(void){
 if(bank!=3)return;
 arp.enabled=!arp.enabled;ar_clear(&arp);an_all_off(&dsp);arp_note=-1;
 if(arp.enabled)for(int k=0;k<27;k++)if(held_notes&(1u<<k))ar_add(&arp,key_note(k),panel.key_vel[k]?panel.key_vel[k]:110);
 set_page(AN_ARP);
}
static void arp_event(void){
 int n=0,v=0,r=ar_sample(&arp,&dsp.p,dsp.bpm,1,&n,&v);
 if(r){if(arp_note>=0)an_note_off(&dsp,arp_note);arp_note=-1;if(r>0){an_note_on(&dsp,n,v);arp_note=n;}}
}
/* Save version 0.4 only. Previous flash format is not imported. */
typedef struct {uint32_t magic;AnParams params[AN_ENGINE_COUNT];uint16_t bpm;uint8_t engine,master,tape,check;} Saved;
static uint8_t checksum(const uint8_t*p,uint32_t n){uint8_t a=0;while(n--)a=(uint8_t)(a+*p++);return a;}
static void save(void){
 Saved s;fill(&s,0,sizeof s);s.magic=0x414e3034u;patches[dsp.engine]=dsp.p;copy(s.params,patches,sizeof patches);s.engine=dsp.engine;s.bpm=dsp.bpm;s.master=dsp.master;s.tape=dsp.tape;s.check=checksum((const uint8_t*)&s,(uint32_t)offsetof(Saved,check));
 copy(flash,&s,sizeof s);dirty++;screen_dirty=1;
}
static void restore(void){
 Saved s;copy(&s,flash,sizeof s);
 if(s.magic!=0x414e3034u||s.check!=checksum((const uint8_t*)&s,(uint32_t)offsetof(Saved,check))||s.engine>=AN_ENGINE_COUNT)return;
 copy(patches,s.params,sizeof patches);for(int i=0;i<AN_ENGINE_COUNT;i++)an_sanitize(&patches[i]);
 bank=an_family(s.engine);slot=s.engine-an_first(bank);dsp.engine=s.engine;dsp.p=patches[s.engine];dsp.bpm=(uint16_t)bound(s.bpm,40,240);dsp.master=(uint8_t)bound(s.master,0,100);dsp.tape=s.tape?1:0;
}
static void do_button(int i,int longpress){
 switch(i){
 case 0:if(longpress)set_page(AN_RACK);else set_page(page==AN_COLORFX?AN_MOTIONFX:page==AN_MOTIONFX?AN_ECHO:page==AN_ECHO?AN_TAPE:page==AN_TAPE?AN_VERB:page==AN_VERB?AN_DECAYFX:page==AN_DECAYFX?AN_RACK:page==AN_RACK?AN_INSERT:AN_COLORFX);break;
 case 1:set_page(bank==2?(page==AN_RISE_SYNC?AN_CLOCK:AN_RISE_SYNC):AN_CLOCK);break;
 case 2:set_page(longpress||page==AN_ENV?AN_MODENV:AN_ENV);break;
 case 3:if(longpress)set_page(page==AN_MATRIX1?AN_MATRIX2:AN_MATRIX1);else set_page(page==AN_LFO1?AN_LFO2:AN_LFO1);break;
 case 4:if(longpress)set_page(AN_FILTER);else set_page(bank==3?(page==AN_OSC?AN_OSC2:page==AN_OSC2?AN_VOICE:page==AN_VOICE?AN_FILTER:AN_OSC):(page==AN_OSC?AN_FILTER:AN_OSC));break;
 case 5:if(longpress)set_page(page==AN_CLOCK?AN_SYSTEM:AN_CLOCK);else tap();break;
 case 6:if(longpress)panic();set_page(AN_MAIN);break;
 case 7:if(!longpress)save();break;
 case 8:if(bank==3){if(longpress)set_page(page==AN_ARP?AN_ARP2:AN_ARP);else toggle_arp();}break;
 case 9:if(longpress){dsp.p=an_presets[dsp.engine];changed();}else set_page(AN_DIRT);break;
 case 10:if(longpress)toggle_latch();break;
 case 11:break; /* No capture, no motion record. */
 case 12:case 13:if(!longpress){panic();octave=bound(octave+(i==12?-1:1),-3,3);changed();}break;
 default:break;
 }
}
static void inputs(void){
 uint32_t held=panel.keys;blocked_keys&=held;held&=~blocked_keys;
 uint32_t keys=(held|panel.keys_tap)&~blocked_keys;panel.keys_tap=0;
 uint32_t down=keys&~prev_keys,up=prev_keys&~keys;prev_keys=keys;
 uint32_t bs=panel.buttons|panel.buttons_tap;panel.buttons_tap=0;
 uint32_t bd=bs&~prev_buttons,bu=prev_buttons&~bs;prev_buttons=bs;
 #define B(n) (1u<<button_ids[(n)])
 dsp.mods=0;
 if(bs&B(12)&&long_fired&B(12))dsp.mods|=AN_PITCH_DOWN;
 if(bs&B(13)&&long_fired&B(13))dsp.mods|=AN_PITCH_UP;
 for(int i=0;i<14;i++){
  uint32_t bit=B(i);
  if(bd&bit){btn_start[i]=now;long_fired&=~bit;if(i==10){button_play=1;note_on(key_note(4),110);}}
  if((bs&bit)&&!(long_fired&bit)&&now-btn_start[i]>=450){long_fired|=bit;do_button(i,1);}
  if(bu&bit){if(i==10){button_play=0;note_off(key_note(4));}else if(!(long_fired&bit))do_button(i,0);long_fired&=~bit;}
 }
 for(int k=0;k<27;k++)if(down&(1u<<k)){
  int vel=panel.key_vel[k]?panel.key_vel[k]:110;
  held_notes|=1u<<k;held_key=k;note_on(key_note(k),vel);
 }
 for(int k=0;k<27;k++)if(up&(1u<<k)){
  if(held_notes&(1u<<k)){held_notes&=~(1u<<k);note_off(key_note(k));}
  if(held_key==k){held_key=-1;for(int j=0;j<27;j++)if(held_notes&(1u<<j))held_key=j;
   if(held_key>=0&&!latch&&!arp.enabled&&(bank<2||(bank==3&&dsp.p.voice_mode)))note_on(key_note(held_key),panel.key_vel[held_key]?panel.key_vel[held_key]:110);}
 }
 dsp.pressure=(int16_t)(held_key>=0?bound(panel.key_lean[held_key],0,127):midi_pressure);
 for(int k=0;k<7;k++){
  int delta=panel.enc[encoder_ids[k]];panel.enc[encoder_ids[k]]=0;delta=bound(delta,-100,100);if(!delta)continue;screen_dirty=1;
  if(k==0)dsp.bpm=(uint16_t)bound(dsp.bpm+delta,40,240);
  else if(k==1){int b=bound(bank+delta,0,3);if(b!=bank){load_slot(0,b);set_page(AN_MAIN);}}
  else if(k==2)load_slot(bound(slot+delta,0,an_count(bank)-1),bank);
  else an_edit(&dsp,page,k-3,delta);
 }
 uint32_t m=(uint32_t)bound(panel.master,0,1023);if(m!=prev_master){prev_master=m;dsp.master=(uint8_t)(m*100/1023);screen_dirty=1;}
 #undef B
}
EXPORT uint32_t rfm1_version(void){return 1;}
/* No imported functions; the host's ABI functions are flat exports. */
EXPORT void rfm1_options(uint32_t path,int no_flash,int save_on_exit,int headless){(void)path;(void)no_flash;(void)save_on_exit;(void)headless;}
EXPORT int rfm1_boot_options(int fail,uint32_t reason,int stage){(void)fail;(void)reason;(void)stage;return 1;}
EXPORT void rfm1_init(int demo){
 (void)demo;an_init(&dsp);copy(patches,an_presets,sizeof patches);slot=bank=page=latch=button_play=midi_pressure=octave=0;held_key=-1;held_notes=blocked_keys=long_fired=0;ar_init(&arp);arp_note=-1;prev_keys=prev_buttons=now=last_frame=tap_time=clock_time=clock_sum=clock_count=0;screen_dirty=1;epoch++;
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
 if((st&0xf0)==0x90&&vel)note_on(note,vel);
 else if((st&0xf0)==0x90||(st&0xf0)==0x80)note_off(note);
 if(st==0xf8){uint32_t dt=now-clock_time;if(clock_time&&dt>=5&&dt<=80){clock_sum+=dt;if(++clock_count>=24){dsp.bpm=(uint16_t)bound((int)((60000u+clock_sum/2)/clock_sum),40,240);clock_count=clock_sum=0;screen_dirty=1;}}else clock_count=clock_sum=0;clock_time=now;}
 if((st&0xf0)==0xb0&&(note==120||note==123)){panic();}
 if((st&0xf0)==0xd0)midi_pressure=note;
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
 if(which>=0&&which<8){if(which==0)s="BPM";else if(which==1)s="ENGINE";else if(which==2)s="PRESET";else if(which==7)s="MASTER";else s=an_param_name(page,which-3,dsp.engine);}
 else if(which>=8&&which<22)s=buttons[which-8];
 else if(which>=22&&which<38)s=note_names[white_key[which-22]];
 else if(which>=38&&which<49){static const char*const names[11]={"F#","G#","A#","C#","D#","F#","G#","A#","C#","D#","F#"};s=names[which-38];}
 return (uint32_t)(uintptr_t)s;
}
static const Descriptor desc={
 6,"anomaly","ANOMALY OS",AN_VERSION,AN_SOURCE,"anomaly",AN_LICENSE,0,sizeof(flash),
 {"FX RACK","SYNC","ADSR","LFO/MATRIX","OSC/FILTER","TAP/CLOCK","HOME/PANIC","SAVE","ARP","DIRT","TRIGGER","UNASSIGNED","OCT -","OCT +"},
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

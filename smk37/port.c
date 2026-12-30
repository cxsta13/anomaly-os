// SPDX-License-Identifier: GPL-3.0-only
extern volatile int midi28;
extern void performance_tick(uint32_t);
extern void smk_note(int,int),smk_setup(void),smk_focus(int),smk_fade(int,int,int),smk_wheel(int,int),smk_panic(void);
extern int smk_pad_state(int);
extern void smk_service(void),smk_restore(void);
static void fm1_fault(const fm1_crash_t *c){(void)c;fm1_reboot();}
static volatile int level=620,updating;
void fm1_alnk0_irq(void){
    static float gain;
    felucca_dbg.in_audio=1;
    uint8_t p=fm1_audio_pending();
    fm1_audio_ack_aux(p);
    if(p&FM1_AUDIO_HALF){
        int32_t *o=abuf+fm1_audio_free_half()*HALF_WORDS;
        if(updating)memset(o,0,HALF_WORDS*4);
        else {
            int held=h1_global_volume();
            float f=(held<0?level:held)*.001f*h1_volume_cap()*.001f;
            float target=f*f*f*f;
            h1_render(o,HALF_FRAMES);
            for(int i=0;i<HALF_WORDS;i+=2){
                gain+=.004f*(target-gain);
                o[i]=(int32_t)(o[i]*gain);o[i+1]=(int32_t)(o[i+1]*gain);
            }
        }
        fm1_audio_ack_half();
    }
    felucca_dbg.in_audio=0;
}
extern void isr_alnk0(void);
static void midi_out37(uint8_t s,uint8_t x,uint8_t y){
    int audio=felucca_dbg.in_audio;uint32_t lock=audio?0:irq_save();
    midi_out_event((s>=248?15:s>>4)|((uint32_t)s<<8)|((uint32_t)x<<16)|((uint32_t)y<<24));
    if(!audio)irq_restore(lock);
}
static const int8_t map37[18]={-1,-1,-1,-1,H1_BTN_OCTDN,H1_BTN_OCTUP,H1_BTN_ARP,H1_BTN_LFO,H1_BTN_SEL,H1_BTN_ENV,H1_BTN_GLO,H1_BTN_SAVE,H1_BTN_HOME,H1_BTN_EDIT,H1_BTN_FX,H1_BTN_SEQ,H1_BTN_PLAY,H1_BTN_REC};
static int bank37;
/* Main loop only. Never re-enter the panel or change pages from the renderer. */
static void notes37(void){
    if(smk_lost||midi_in_overflow){
        smk_extq_r=smk_extq_w;mi_r=mi_w;smk_lost=midi_in_overflow=0;smk_panic();
    }
    int ev;
    while((ev=smk_extkey_take())>=0)smk_note(ev>>8,ev&127);
}
static void usb_notes37(void){
    for(int j=0;mi_r!=mi_w&&j<64;j++){
        uint32_t msg=midi_in_q[mi_r%MQ];mi_r++;
        h1_midi(msg>>8,(msg>>16)&127,(msg>>24)&127);
    }
}
static void input37(void){
    static int last[4],settle=1,lastb=10000,lastm=-1;
    performance_tick(fm1_ms);
    uint32_t up,down=fm1_input_edges(&up);
    if(down&1){h1_button(H1_BTN_EDIT,1);h1_button(H1_BTN_SAVE,1);h1_button(H1_BTN_SAVE,0);h1_button(H1_BTN_EDIT,0);}
    if(down&2){bank37=(bank37+1)%3;settle=1;h1_toast(bank37==0?"FILTER + FX":bank37==1?"PART MIX":"ECHO + VERB");}
    if(down&4)smk_focus(0);
    if(down&8)smk_focus(1);
    for(int i=4;i<18;i++){
        if(down&(1u<<i))h1_button(map37[i],1);
        if(up&(1u<<i))h1_button(map37[i],0);
    }
    int d=fm1_enc_take(0);
    level=clamp(level+d*20,0,1000);h1_master(level);
    for(int i=1;i<8;i++){d=fm1_enc_take(i);if(d)h1_encoder(i-1,d);}
    notes37();
    usb_notes37();
    if(fm1_in.frames<300)return;
    smk_wheels();
    if(smk_bend14!=lastb||smk_modw!=lastm)smk_wheel(lastb=smk_bend14,lastm=smk_modw);
    for(int i=0;i<4;i++){
        int v=fm1_in.fader[i];
        if(settle)last[i]=v;
        if(v-last[i]>=2||last[i]-v>=2||((!v||v==127)&&last[i]!=v))
            smk_fade(bank37,i,last[i]=v);
    }
    settle=0;
}
static void blit37(int x,int y,int w,int h){
    static uint16_t rows[2][240];
    const uint16_t *pal=h1_palette();
    const uint8_t *p=h1_panel()+240*y+x;
    lcd_window(x,y,x+w-1,y+h-1);
    for(int j=0;j<h;j++,p+=240){
        uint16_t *row=rows[j&1];
        notes37();
        if(!(j&3)){performance_tick(fm1_ms);usb_notes37();}
        for(int i=0;i<w;i++){uint16_t v=pal[p[i]];row[i]=(v>>8)|(v<<8);}
        lcd_data(row,2*w);
    }
    lcd_sync();
    notes37();
}
static void fm1_main(void){
    flash_ok=FL_JEDEC_OK(FL_FAR(fl_jedec_ram)());
    lcd_init();fm1_input_init();fm1_adc_init();
    if(flash_ok)smk_trim_load(fm1_xip_ptr(SMK_TRIM_FLASH));
    h1_init(44100);h1_while_drawing(notes37);smk_setup();h1_midi_out(midi_out37);
    if(!bootguard.failed){
        fm1_guard_pc_open();fm1_cpu1_start();fm1_guard_enable(FM1_GUARD_PC);
        if(fm1_c1_on)h1_two_cores(fm1_cpu1_run,fm1_cpu1_wait);
    }
    felucca_dbg.in_audio=0;
    fm1_audio_init(abuf,HALF_WORDS,isr_alnk0,3);
    usb_start();timer5_start();fm1_guard_lock_top();fm1_irq_enable_all();
    if(flash_ok)ota_boot_cleanup();
    smk_restore();
    uint32_t frame=0;
    for(;;){
        fm1_wdt_feed();usb_retry(fm1_ms);
        if(fm1_ms>30000)bootguard.failed=bootguard.pending=0;
        ota_service();
        if(usb.ota_req){
            usb.ota_req=0;updating=1;smk_panic();
            if(flash_ok)ota_session();
            updating=0;
        }
        if(usb.uboot_req){fm1_audio_stop();usb_detach();fm1_delay_ms(30);bootguard.pending=0;fm1_enter_uboot();}
        input37();
        if(fm1_ms-frame<20)continue;
        frame=fm1_ms;
        smk_service();h1_frame(frame);h1_present(blit37);
        uint32_t mask=h1_button_leds();
        for(int i=4;i<18;i++)fm1_led[i]=(mask>>map37[i])&1;
        fm1_led[1]=bank37!=0;
        for(int i=0;i<16;i++){
            int v=smk_pad_state(i);
            static const uint8_t rgb[][3]={{0,0,0},{0,0,22},{24,0,28},{52,8,30},{55,0,0},{50,24,0},{0,38,10},{12,12,12},{4,0,6},{8,0,0},{0,6,2}};
            padled_set(SMK_PAD_OF_WHITE(i),rgb[v][0],rgb[v][1],rgb[v][2]);
        }
        padled_flush();
    }
}
static int erase37(uint32_t a){
    uint32_t took,f=irq_save();
    audio_silence();
    int rc=FL_FAR(fl_erase4k_ram)(a,&took);
    irq_restore(f);
    return rc;
}
#include "store.h"

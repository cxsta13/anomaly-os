# SPDX-License-Identifier: GPL-3.0-only
# Run inside genkigenki/Felucca b67312cd, passing the patched H1 directory.
import sys,shutil
from pathlib import Path as P
here=P(__file__).resolve().parent
core=P('firmware/anomaly')
shutil.copytree(P(sys.argv[1])/'core',core,dirs_exist_ok=True)
src=P('firmware/src')
shutil.copy(here/"store.h",src)
def cut(s,a,b):return s[s.index(a):s.index(b,s.index(a))]
main=(src/'main.c').read_text()
audio=(src/'audio.c').read_text()
ota=(src/'ota_hw.c').read_text()
storage=(src/'storage_hw.c').read_text()
head=(src/'felucca.c').read_text().split('#include "felucca_tables.h"')[0]
assert '#include "smk_input.h"' in head
parts=[head, '#define RING_PUBLISH() __asm__ volatile("" ::: "memory")','\n'.join((src/'core.h').read_text().splitlines()[389:391]),  '#include "h1.h"\n#include "libc.c"\n#include "lcd.c"\n#define HALF_FRAMES 128u\n#include "usb.c"',
audio.split('static void audio_block')[0],main.split('static void hexs')[0],
'#include "fm1_flash.h"',storage.split('#if BOARD_SMK37')[0],
'#include "ota.c"',ota.split('static void ota_show')[0],
'static void ota_show(uint32_t step,int32_t code){lcd_fill(0,110,240,20,step==9 && code<0 ? 0xf800:0x07e0);}',
ota[ota.index('static void ota_commit'):],
'static int clamp(int x,int lo,int hi){return x<lo?lo:x>hi?hi:x;}\nstatic int16_t smk_bend14;static uint8_t smk_modw;',
cut(main,'static void smk_wheels(void)','\n#endif'),
(here/'port.c').read_text(),main[main.index('void fm1_cstart(void)'):]]
(src/'anomaly37.c').write_text('\n'.join(parts))
def edit(path,a,b):
 s=path.read_text()
 assert a in s,a
 path.write_text(s.replace(a,b))
h=P('firmware/hal/smk_input.h')
edit(h,'#define SMK_EXTQ 32u','#define SMK_EXTQ 128u\nstatic volatile int smk_lost;')
edit(h,'== smk_extq_r)\n        return;', '== smk_extq_r){smk_lost=1;return;}')
edit(h,'if (k >= SMK_KEY_F3 && k < SMK_KEY_F3 + 27u) {','smk__extq(k,vel);\n    if (k >= SMK_KEY_F3 && k < SMK_KEY_F3 + 27u) {')
edit(h,'} else {\n        smk__extq(k, vel);\n    }','}')
edit(h,'int32_t n0 = smk_pad_piano','smk__extq(37+SMK_WHITE_OF_PAD(pad),vel);\n    int32_t n0 = smk_pad_piano')
u=core/'ui.c'
edit(u,'key_note[H1_NKEYS]','key_note[53]')
edit(u,'key_down[H1_NKEYS]','key_down[53]')
edit(u,'i<H1_NKEYS;i++)key_down','i<53;i++)key_down')
edit(u,'int src=midi?key+32:key;', 'int src=midi?key+64:key;')
edit(u,'int k=midi?key-(29+12*ch[8]):key;', 'int k=midi?key-(29+12*ch[8]):(key>=37?key-37:key-5);')
edit(u,'int raw=midi?key:53+key;', 'int raw=midi?key:(key<37?48+key:53+key-37);')
old=cut(u.read_text(),'SMALL void h1_key(', 'static uint32_t clock_at')
edit(u,old,old.replace('h1_key(int key, int down)','smk_note(int key,int velocity)').replace('if (key < 0 || key >= H1_NKEYS)','int down=velocity>0; if(key<0||key>=53)').replace('KEYVEL[opt[OPT_KEYVEL]]','iclamp((velocity*KEYVEL[opt[OPT_KEYVEL]]+63)/127,1,127)'))
u.write_text(u.read_text()+'\n'+(here/'panel.c').read_text())
ld=P('firmware/app.ld')
edit(ld,'LENGTH = 72K','LENGTH = 108K')
edit(ld,'0x01C1A000, LENGTH = 0x5A000','0x01C23000, LENGTH = 0x51000')
p=P('tools/build.py')
edit(p,'FW / "src" / "felucca.c", "-o"', 'FW / "src" / "anomaly37.c", "-o"')
edit(p,'flags.append(f\'-DFELUCCA_ID=', 'flags.extend(["-Ifirmware/anomaly","-DH1_DEVICE=1",\'-DH1_RELEASE="0.29.0-test"\'])\n    flags.append(f\'-DFELUCCA_ID=')
edit(p,'           cmain)', '''           cmain, *(("cc",*flags,"-c",f,"-o",OUT/("a_"+f.stem+".o")) for f in sorted((FW/"anomaly").glob("*.c"))))''')
edit(p,'OUT / "felucca.o", "-o", elf)', 'OUT / "felucca.o", *sorted(OUT.glob("a_*.o")), "-o", elf)')
edit(p,'if not (FW / "engines" / "src" / "felucca_engine.h").exists():','if not (FW / "anomaly" / "h1.h").exists():')
edit(p,'ex.submit(generate)','ex.submit(lambda: None)')
edit(p,'"smk37": "felucca-smk37"','"smk37": "anomaly-smk37-pro-0.29.0-test"')
edit(p,'PRODUCT = fm1pkg_make.BOARDS[BOARD][2]', 'assert BOARD=="smk37" and model=="pro"\n    PRODUCT = "SMK-37 Pro_923"')
# Distinguish the application from the upstream board firmware. Keep the updater identity.
edit(src/'usb.c',"{16, 3, 'F', 0, 'e', 0, 'l', 0, 'u', 0, 'c', 0, 'c', 0, 'a', 0}", "{24, 3, 'A',0,'N',0,'O',0,'M',0,'A',0,'L',0,'Y',0,' ',0,'S',0,'M',0,'K',0}")

# Match H1's AC79 hardware floating point ABI for the application only.
edit(p,'flags.extend(["-Ifirmware/anomaly"', 'flags.extend(["-mcpu=r3","-mfprev1","-ffp-contract=off","-Ifirmware/anomaly"')
edit(p,'("common/bin/objdump", "-d",', '("common/bin/objdump", "-d", "-mcpu=r3",')

edit(u,'static Shape draft;', '''static Shape draft, eighth[4];
static int pad_mode,scene_mode,armed37,overflow37;
static int lib_button(int,int),lib_open;
static void lib_draw(void),lib_turn(int,int),lib_enter(int),preset37(int),mode37(int),cancel37(void);
static int pad37(int,int);
static Shape *shape37(int k){return k==7?&eighth[ch[1]]:&bank.slots[ch[1]][k];}''')
edit(u,'&bank.slots[ch[1]][ch[2]]','shape37(ch[2])')
edit(u,'Shape *b=&bank.slots[ch[1]][k]','Shape *b=shape37(k)')
edit(u,'"A#","B"},*const splits','"A#","B","P8"},*const splits')
edit(u,'"SLOT",PK_ENUM,6','"SLOT",PK_ENUM,7')
edit(u,'perf_mode!=PERF_CHORD||n<4','perf_mode!=PERF_CHORD||n<5')
edit(u,'if(draft.n>=(perf_mode==PERF_CHORD?4:6)){toast(perf_mode==PERF_CHORD?"4 MAX"', 'if(draft.n>=(perf_mode==PERF_CHORD?5:6)){overflow37=1;toast(perf_mode==PERF_CHORD?"5 MAX"')
edit(u,'else if(draft.n){*selected()', 'else if(overflow37){draft.n=0;toast("TAKE CANCELLED",0,0,0,-1);}else if(draft.n){*selected()')
edit(u,'if(v){ch[0]=1;st.keys[3]=0;draft.n=0;}', 'if(v){overflow37=0;ch[0]=1;st.keys[3]=0;draft.n=0;}')
edit(u,'if(!ch[3]&&(unsigned)k<7)','if(perf_mode!=PERF_CHORD&&!pad_mode&&!ch[3]&&(unsigned)k<7)')
edit(u,'int trig=d1>=29+12*ch[8]&&d1<36+12*ch[8];','int trig=0; /* CH+LEAD reserves MIDI for the lead. */')
edit(u,'int anchor=midi && ch[0]?', 'int anchor=midi && ch[0] && perf_mode!=PERF_CHORD?')
edit(u,'if(ch_input(key,down,0,','if(pad37(key,down))return; if(ch_input(key,down,0,')
edit(u,'if(mode==perf_mode)return;', 'if(mode==perf_mode)return;cancel37();pad_mode=mode==PERF_CHORD;')
edit(u,'SMALL void h1_button(int btn,int down){','''SMALL void h1_button(int btn,int down){
    if(lib_open && lib_button(btn,down))return;''')
edit(u,'btn_ms[btn]=now;btn_fired[btn]=0;', '''btn_ms[btn]=now;btn_fired[btn]=0;
    if(btn_held&(1u<<H1_BTN_HOME)){
        int modes[]={H1_BTN_SAVE,H1_BTN_ARP,H1_BTN_PLAY};
        for(int j=0;j<3;j++)if((btn==H1_BTN_HOME||btn==modes[j])&&(btn_held&(1u<<modes[j]))){
            btn_fired[H1_BTN_HOME]=btn_fired[modes[j]]=1;
            mode37(j);return;
        }
    }''')
edit(u,'switch (enc) {\n    case H1_ENC_ALGO:\n        set_instrument(advance(st.inst,d));','''if(lib_open){lib_turn(enc,d);return;}
    switch (enc) {
    case H1_ENC_ALGO:
        set_instrument(advance(st.inst,d));''')
edit(u,'set_algo(st.ip[st.inst].algo + d);','preset37(d);')
edit(u,'if (page == PG_HOME) {\n        f32 dim=', 'if(lib_open)lib_draw();else if (page == PG_HOME) {\n        f32 dim=')
edit(u,'draw_hud();','draw_hud();if(scene_mode)fit_text(120,50,"SCENES",12,160,1);')
edit(u,'ch_step();toast(ch_names[k],0,0,0,-1);','ch_step();if(pad_mode)toast(banks[ch[1]],k+1,1,"", -1);else toast(ch_names[k],0,0,0,-1);')
s=core/'synth.c'
edit(s,'begin=role?4:0;end=role?8:4;', 'begin=role?(audio_mode==PERF_CHORD?5:4):0;end=role?8:(audio_mode==PERF_CHORD?5:4);')
edit(s,'iclamp(vcap-1,2,4)','iclamp(vcap-1,2,5)')
for k in 'ij':
    edit(s,f'{k}=role*4;{k}<role*4+4;',f'{k}=role?(audio_mode==PERF_CHORD?5:4):0;{k}<(role?8:(audio_mode==PERF_CHORD?5:4));')

edit(u,'static void ch_change(int i,int v){','static void ch_change(int i,int v){if(armed37)cancel37();')
edit(u,'if(b==H1_BTN_HOME && t>650){btn_fired[b]=1;ch_quiet();','if(b==H1_BTN_HOME && t>650){btn_fired[b]=1;cancel37();ch_quiet();')
h=core/'internal.h'
edit(h,'extern uint8_t character[4];','''extern uint8_t character[4],eq28[5],analog28;
extern volatile unsigned live28;
extern volatile int midi28;''')
edit(s,'ring[2][256],bass','ring[2][1024],bass')
p=s.read_text()
a=p.index('static inline f32 cassette_read')
b=p.index('f32 osc_bank',a)
s.write_text(p[:a]+p[a:b].replace('&255]','&1023]').replace('wow=v[1]*v[1],flutter=v[2]*v[2]','wow=v[1],flutter=v[2]').replace('57+54*slow','381+375*slow').replace('3.5f+3.2f*fast','43+42*fast').replace('-.012f,.012f','-.085f,.085f').replace('inc,0,120','inc,0,856').replace('age*2.6f','age*3.8f').replace('1-.79f*age','1-.91f*age')+p[b:])
edit(s,'static void character_run', (here/'master.h').read_text()+'\nstatic void character_run')
edit(s,'character_run(L,R);','character_run(L,R);master28(L,R);')
edit(s,'switch (v->stage) {\n    case 1:\n        v->env += vj.att;', '''f32 vintage=analog28*.01f,skew=(v->idx-3.5f)*.24f*vintage;
    switch (v->stage) {
    case 1:
        v->env += vj.att*(1+.16f*skew);''')
edit(s,'vj.def->render(v, vj.b, vt[i], CTRL);','''float clean=v->pitch;
    v->pitch+=.061f*skew+.09f*vintage*tsin(vintagePhase[v->idx]);
    vj.def->render(v, vj.b, vt[i], CTRL);
    v->pitch=clean;
    if(vintage>0){
        float lp=vintageLP[i],k=.69f+.23f*skew;
        for(int j=0;j<CTRL;j++){lp+=k*(vt[i][j]-lp);vt[i][j]+=vintage*(lp-vt[i][j]);}
        vintageLP[i]=lp;
    }''')
edit(s,'r->b.bend = r->m.bend +','r->b.bend = r->m.bend - 12*fx28[7] +')
edit(s,'v->pitch = v->glide_start = v->target;', 'v->pitch = v->glide_start = v->target;')
edit(s,'static void master28','static void master28')
edit(s,'void (*fn)(uint8_t, uint8_t, uint8_t) = eng_midi_fn;', 'if(midi28)return;void (*fn)(uint8_t, uint8_t, uint8_t) = eng_midi_fn;')
edit(core/'shaping.h','int want=f[3];','int want=f[3];if(!want&&(fx28[0]+fx28[1])>.002f)want=1;')
edit(core/'shaping.h','f32 target=clampf(f[0]+','f32 target=clampf((f[3]?f[0]:100)*(1-.86f*fx28[0])+')
edit(core/'shaping.h','f[1]*.01f+ir','f[1]*.01f+.8f*fx28[1]+ir')
edit(h,'extern volatile unsigned live28;', 'extern volatile unsigned live28;extern float fx28[8];')
edit(core/'fx.c','rack_pre(l,r,bpm,rack);','''if(fx28[2]>.002f){rack[0][0]=1;rack[0][1]=93;rack[0][3]+=fx28[2]*(100-rack[0][3]);}
    if(fx28[3]>.002f){rack[1][0]=2;rack[1][1]=38;rack[1][2]=72;rack[1][3]=90*fx28[3];}
    float echo=maxf(fx28[4],.44f*fx28[5]);
    if(echo>.002f){if(!rack[2][0])rack[2][0]=1;rack[2][3]+=echo*(88-rack[2][3]);}
    if(fx28[5]>.002f)rack[2][2]+=fx28[5]*(88-rack[2][2]);
    if(fx28[6]>.002f){rack[3][0]=1;rack[3][3]+=fx28[6]*(92-rack[3][3]);}
    rack_pre(l,r,bpm,rack);''')
shutil.copy(here/'smk_uart_tx.h',P('firmware/hal'))
port=src/'anomaly37.c'
edit(port,'void fm1_timer5_irq(void)', '''#include "smk_uart_tx.h"
static volatile uint8_t txbuf28[1024];
static volatile unsigned txr28,txw28;
static int txBusy28;
void fm1_timer5_irq(void)''')
edit(port,'fm1_timer5_ack();','''fm1_timer5_ack();
    if(txr28!=txw28&&(!txBusy28||smk_uart1_tx_done())){
        smk_uart1_tx_put(txbuf28[txr28++&1023]);txBusy28=1;
    }''')
edit(port,'usb_start();timer5_start();','smk_uart1_tx_init();usb_start();timer5_start();')
edit(port,'static void midi_out37(','''extern volatile int midi28;
extern void enc28(int,int);
static void midi_out37(''')
edit(port,'midi_out_event((s>=248?', '''if(midi28&&s<240&&txw28-txr28<=1021){
        unsigned j=txw28;
        txbuf28[j++&1023]=s;txbuf28[j++&1023]=x;txbuf28[j++&1023]=y;
        txw28=j;
    }
    midi_out_event((s>=248?''')
edit(port,'level=clamp(level+d*20,0,1000);h1_master(level);','if(midi28){if(d)enc28(0,d);}else{level=clamp(level+d*20,0,1000);h1_master(level);}')
edit(port,'float target=f*f*f*f;', 'float target=midi28?0:f*f*f*f;')
edit(port,'if(down&2){bank37','if(!midi28&&(down&2)){bank37')
edit(port,'if(down&1){h1_button','if(!midi28&&(down&1)){h1_button')
edit(port,'if(down&4)smk_focus(0);','if(down&4)smk_focus(0);')
edit(u,'static Shape draft, eighth[4];','''static int screen28,fxmode28;
static int button28(int,int),note28(int,int),lights28(int);
static void draw28(void),start28(void),read28(void),focus28(int),wheels28(int,int),cc28(int,int),recognize28(int*,int);
void enc28(int,int);
static Shape draft, eighth[4];''')
edit(u,'if(lib_open && lib_button(btn,down))return;', 'if(lib_open && lib_button(btn,down))return; if(button28(btn,down))return;')
edit(u,'if(lib_open){lib_turn(enc,d);return;}','if(lib_open){lib_turn(enc,d);return;}if(screen28){enc28(enc+1,d);return;}')
edit(u,'if(lib_open)lib_draw();else if','if(lib_open)lib_draw();else if(screen28)draw28();else if')
edit(u,'draw_hud();if(scene_mode)', 'draw_hud();if(fxmode28)fit_text(120,50,"PERFORM FX",12,160,1);if(scene_mode)')
edit(u,'if(pad37(key,down))return;', 'if(note28(key,velocity))return; if(pad37(key,down))return;')
edit(u,'void h1_midi(uint8_t status, uint8_t d1, uint8_t d2)\n{','void h1_midi(uint8_t status, uint8_t d1, uint8_t d2)\n{if(midi28)return;')
edit(u,'smk_setup(void){','smk_setup(void){start28();')
edit(u,'smk_focus(int b){','smk_focus(int b){if(screen28){focus28(b);return;}')
edit(u,'smk_wheel(int bend,int mod){','smk_wheel(int bend,int mod){if(midi28){wheels28(bend,mod);return;}')
edit(u,'smk_fade(int bank,int i,int value){','smk_fade(int bank,int i,int value){if(midi28){if(screen28==1)cc28(8+i,value);return;}')
edit(u,'void smk_restore(void){','void smk_restore(void){read28();')
edit(u,'int smk_pad_state(int i){','int smk_pad_state(int i){if(led_mode==4)return 0;if(screen28||fxmode28)return lights28(i);')
edit(u,'static void mode37(int action){','static void mode37(int action){live28=fxmode28=0;')
edit(u,'{"CLOSE","OPEN","DROP 2"}','{"ORIGINAL","OPEN","DROP 2","DROP 3","ROOTLESS","QUARTAL","CLOSE","SMOOTH"}')
edit(u,'"VOICING",PK_ENUM,2','"VOICING",PK_ENUM,7')
edit(u,'if(n>2&&harmony[2]==1)', '''if(n>=3&&harmony[2]==3)a[n-3]-=12;
 if(n>=3&&harmony[2]==4){
    int root=recognizeRoot28(a,n);
    for(int i=0;quality28>=0&&i<n;i++)if(a[i]%12==root){for(int j=i+1;j<n;j++)a[j-1]=a[j];n--;break;}
 }
 if(harmony[2]==5)for(int i=1;i<n;i++)a[i]=a[0]+5*i;
 if(harmony[2]==6)for(int i=1;i<n;i++)while(a[i]>=a[0]+12)a[i]-=12;
 if(n>2&&harmony[2]==1)''')
edit(u,'static int screen28,fxmode28;', 'static uint8_t played28[37];static int quality28;static int recognizeRoot28(int*,int);static int screen28,fxmode28;')
edit(u,'if(harmony[3]&&prev_count==n)','if((harmony[3]||harmony[2]==7)&&prev_count==n)')
edit(u,'else toast(ch_names[k],0,0,0,-1);','else toast(ch_names[k],0,0,0,-1);recognize28(a,n);')
edit(u,'if(armed37!=2||!down||key_down[key])return 0;', 'if(armed37!=2||!down||key_down[key])return 0;')
edit(s,'    v->serial++;\n    if (inst == cur_i)', '''    if(analog28&&!tied&&(inst==INST_BRASS||inst==MAM||inst==INST_ALCHEMIST||inst==9||inst==7)){
        float offset=vintagePhase[v->idx]*(analog28*.01f);
        v->ph[0]=fractf(v->ph[0]+offset);
    }
    v->serial++;
    if (inst == cur_i)''')
u.write_text(u.read_text()+'\n'+(here/'stage.h').read_text())
edit(u,'if(page==PG_PLAY&&i==0){','if(page==PG_CHAR&&i<3&&v&&!character[3])character[3]=100;\n    if(page==PG_PLAY&&i==0){')
edit(u,'static int recognizeRoot28(int*,int);','static void panic28(void);static int recognizeRoot28(int*,int);')
edit(u,'void smk_panic(void){','void smk_panic(void){live28=0;if(midi28)panic28();')
edit(u,'cancel37();ch_quiet();toast("HUSH"', 'live28=0;cancel37();ch_quiet();toast("HUSH"')
edit(u,'if(page==PG_HARM){ch_quiet();','if(page==PG_HARM){cancel37();ch_quiet();')

# The UI's stroke font normally uppercases all lowercase input.
edit(core/'gfx.c',"if (c >= 'a' && c <= 'z') c = (char)(c - 32);", '''if(c=='b'){
        static const uint8_t flat[]={P(2,0),P(2,12),P(6,9),P(7,7),P(6,6),P(4,6),P(2,8),END};
        return flat;
    }
    if (c >= 'a' && c <= 'z') c = (char)(c - 32);''')
edit(u,'if(!overflow37)eng_post_chord(1,n,ch[9],0);','''if(!overflow37){
            int pitches[5];
            for(int i=0;i<draft.n&&i<5;i++)pitches[i]=draft.p[i];
            if(draft.n<=5)recognize28(pitches,draft.n);
            eng_post_chord(1,n,ch[9],0);
        }''')
edit(u,'ch_stop();sounding=k;trigger=source;', 'sort_notes(a,n);ch_stop();sounding=k;trigger=source;')
# Smooth voice reuse without running a second copy of the five chord oscillators.
edit(h,'uint8_t declick;', '''uint8_t bridge_left;
    f32 bridge_start,bridge_pan;
    uint8_t declick;''')
edit(s,'int overlap=single && v->stage', '''int interrupted=join->left && join->left<JOIN_FRAMES && join->old.idx==v->idx;
    int bridge=audio_mode==PERF_CHORD && v->stage && v->part==part && (!single||interrupted||v->bridge_left);
    if(bridge){
        if(v->bridge_left!=JOIN_FRAMES){
            v->bridge_start=v->last;
            v->bridge_pan=v->pan;
        }
        v->bridge_left=JOIN_FRAMES;
        v->tail=0;
    }else v->bridge_left=0;
    int overlap=!bridge && single && v->stage''')
edit(s,'v->declick = was != 0.0f;', 'v->declick = !bridge && was != 0.0f;')
edit(s,'if (v->declick) {', '''if(v->bridge_left){
                    f32 mixed=0,oldpan=clampf(v->bridge_pan+m->panmod,-1.f,1.f);
                    for(n=0;n<CTRL;n++){
                        f32 x=tmp[n]*e0;
                        e0+=de;
                        if(vk<1.f){
                            v->vlp[0]+=(x-v->vlp[0])*vk;
                            v->vlp[1]+=(v->vlp[0]-v->vlp[1])*vk;
                            x=v->vlp[1];
                        }
                        f32 t=smooth01(1.f-v->bridge_left*(1.f/JOIN_FRAMES));
                        mixed=lerpf(v->bridge_start,x*g,t);
                        f32 pos=lerpf(oldpan,pan,t);
                        bl[n]+=mixed*(1.f-maxf(0.f,pos)*.8f);
                        br[n]+=mixed*(1.f+minf(0.f,pos)*.8f);
                        v->bridge_left--;
                    }
                    v->last=mixed;
                    if(!v->bridge_left&&v->stage==4&&v->env<=0){
                        v->stage=0;v->last=v->vlp[0]=v->vlp[1]=0;
                    }
                    continue;
                }
                if (v->declick) {''')

edit(u,'static void ch_reset(void){','static void ch_reset(void){for(int i=0;i<37;i++)played28[i]=0;')
edit(u,'w = g_text_w(toast_s, 15.0f);','w = minf(220.f,g_text_w(toast_s, 15.0f));')
edit(u,'g_text(120.0f, y, toast_s, 15.0f, 2.0f, 1.0f, 1);','fit_text(120.f,y,toast_s,15.f,220.f,1.f);')

// SPDX-License-Identifier: GPL-3.0-only
static void reset37(void);
void smk_setup(void){
    reset37();
    opt[OPT_BEND]=opt[OPT_WHEEL]=opt[OPT_PEDAL]=1;
}
void smk_wheel(int bend,int mod){
    for(int r=0;r<2;r++){
        bend_in[r]=bend_range?bend/(bend<0?8192.f:8191.f):0;
        wheel_in[r]=opt[OPT_WHEEL]?mod/127.f:0;
    }
}

void smk_focus(int b){if(lib_open)return;if(perf_mode)perf_set_focus(b);else h1_encoder(H1_ENC_PRESET,b?1:-1);}
void smk_fade(int bank,int i,int value){
    int v=(value*100+63)/127;
    uint8_t (*q)[4]=st.rack[st.inst];
    if(bank==1)perf_mix[i]=v;
    else if(bank==2){if(i==0)q[2][1]=v;if(i==1)q[2][2]=v;if(i==2)q[3][1]=v;if(i==3)q[3][2]=v;}
    else if(i<2)filter_cfg[st.inst][0][i]=v;
    else q[i][3]=v;
}
void smk_panic(void){cancel37();ch_quiet();}
#if defined(H1_DEVICE) || defined(TEST_STORE)
extern int store37(int,void*,unsigned,int);
#else
static int store37(int id,void *p,unsigned n,int w){return -1;}
#endif
typedef struct {
    char name[11];
    uint8_t inst;
    InstParams ip;
    uint8_t knob[4],macro[4],perf[4],rack[16],lfo[4],sync,mix,matrix[12],
            filter[12],chaos[4],gl[4],osc[24],rnd[2];
} Sound37;
typedef struct {
    Sound37 part[2];
    uint8_t mode,focus,mix[4],tune[4],ctl[4],keys[4],chord[12],harm[4],
            strum[4],trans,fx;
    int8_t oct;
    BankData chords;
    Shape extra[4];uint8_t pads;
} Scene37;
typedef char fit37[(sizeof(Sound37)<=160&&sizeof(Scene37)<=640)?1:-1];
static Scene37 work;
static int user37[NINST],last_scene=-1;
static Sound37 prior[NINST];
static int scene37,index37,cursor37,confirm37,available37;
static const char *status37;
static char savedName37[11],draftName37[11];
static int naming37;
static const char letters[]=" ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-";
static void exchange37(void *record,void *live,unsigned n,int load){
    uint8_t *a=record,*b=live;
    for(unsigned j=0;j<n;j++){if(load)b[j]=a[j];else a[j]=b[j];}
}
#define SYNC37(field,value) exchange37(&s->field,&(value),sizeof(s->field),load)
static void sound37(Sound37 *s,int i,int load){
    s->inst=i;
    SYNC37(ip,st.ip[i]);SYNC37(knob,KNOBS_NOW(i)[0]);SYNC37(macro,st.macro[i]);
    SYNC37(perf,st.perf[i]);SYNC37(rack,st.rack[i]);SYNC37(lfo,st.lfo2[i]);
    SYNC37(sync,st.syncs[i]);SYNC37(mix,st.mix7[i]);SYNC37(gl,glide[i]);
    SYNC37(filter,filter_cfg[i]);SYNC37(chaos,chaos_env[i]);SYNC37(rnd,random_opts[i]);
    exchange37(s->matrix,perf_mode?perf_matrix[i]:st.matrix,12,load);
    if(i==MAM)SYNC37(osc,mamm[s->ip.algo%8]);
}
static void snapshot37(int load){
    Scene37 *s=&work;
    if(!scene37){sound37(s->part,st.inst,load);return;}
    SYNC37(mode,perf_mode);SYNC37(focus,perf_focus);SYNC37(mix,perf_mix);
    SYNC37(tune,perf_tune);SYNC37(ctl,mixctl);SYNC37(keys,st.keys);
    SYNC37(chord,ch);SYNC37(harm,harmony);SYNC37(chords,bank);SYNC37(extra,eighth);
    if(load)pad_mode=perf_mode==PERF_CHORD;else s->pads=pad_mode;
    SYNC37(strum,st.strum);SYNC37(trans,opt[OPT_TRANS]);SYNC37(fx,opt[OPT_FX]);SYNC37(oct,st.octave);
    for(int r=0;r<2;r++){
        if(load)perf_inst[r]=s->part[r].inst;
        if(!r||perf_mode)sound37(&s->part[r],perf_inst[r],load);
        else s->part[r].inst=perf_inst[r];
    }
    if(load){
        st.keys[3]=ch[3]=ch[11]=draft.n=needs_save=save_error=0;
        perf_chaos_mask=1u<<perf_focus;
        eng_post_perf(perf_mode,perf_inst[0],perf_inst[1]);
    }
}
#undef SYNC37
static int slot37(int write){
    return store37((scene37?120:8*st.inst)+index37,&work,scene37?sizeof work:sizeof(Sound37),write);
}
static void preview37(void){
    confirm37=0;status37=0;
    available37=slot37(0);
    if(available37<=0){
        for(unsigned i=0;i<sizeof work;i++)((uint8_t*)&work)[i]=0;
        char *p=put_i(put_s(work.part[0].name,scene37?"SCENE ":"USER "),index37+1);
        while(p<work.part[0].name+10)*p++=' ';
    }
    work.part[0].name[10]=0;
    for(int i=0;i<11;i++){
        savedName37[i]=work.part[0].name[i];
        if(naming37)work.part[0].name[i]=draftName37[i];
    }
    if(available37<0)status37="FLASH ERROR";
}
static int sceneBits,recordCount,dirty37;
static uint8_t recording[37],padHeld[16];
typedef struct {BankData chords;Shape extra[4];} PadBank;
static PadBank pending37;
static int chords_ok(BankData *b,Shape *extra){
    for(int i=0;i<4;i++)for(int j=0;j<8;j++){
        Shape *q=j==7?&extra[i]:&b->slots[i][j];
        if(q->n>6)return 0;
        for(int k=0;k<q->n;k++)if(q->p[k]>127)return 0;
    }
    return 1;
}
void smk_restore(void){
    sceneBits=0;
    for(int i=0;i<16;i++)if(store37(120+i,&work,sizeof work,0)==1)sceneBits|=1<<i;
    PadBank loadedBank;
    pending37.chords=bank;
    for(int j=0;j<4;j++)pending37.extra[j]=eighth[j];
    if(store37(136,&loadedBank,sizeof loadedBank,0)==1&&chords_ok(&loadedBank.chords,loadedBank.extra)){
        pending37=loadedBank;
        bank=pending37.chords;
        for(int i=0;i<4;i++)eighth[i]=pending37.extra[i];
    }
}
static void queue37(void){
    // A scene owns its chord snapshot. Merge only the edited slot into the global bank.
    for(int i=0;i<4;i++)pending37.chords.magic[i]=bank.magic[i];
    if(ch[2]==7)pending37.extra[ch[1]]=eighth[ch[1]];
    else pending37.chords.slots[ch[1]][ch[2]]=*selected();
    dirty37=1;needs_save=0;
}
void smk_service(void){
    if(needs_save)queue37();
    if(dirty37&&!lib_open&&h1_silent()){
        dirty37=0;
        int rc=store37(136,&pending37,sizeof pending37,1);
        save_error=rc!=1;
        h1_toast(save_error?"CHORD SAVE ERR":"CHORD SAVED");
    }
}
static void cancel37(void){
    if(armed37==2){
        for(int i=0;i<37;i++)if(recording[i]){
            eng_post_chord(0,recording[i]-1,0,0);recording[i]=0;
        }
        draft.n=0;
    }
    recordCount=armed37=overflow37=0;
}
static void mode37(int action){
    cancel37();
    if(ch[3]){ch_quiet();draft.n=ch[3]=0;}
    page=PG_HOME;name_t=9;
    if(!action){lib_enter(scene_mode);return;}
    if(action==2){
        scene_mode=!scene_mode;
        if(scene_mode)ch_quiet();
        h1_toast(scene_mode?"SCENE PADS":pad_mode?"CHORD PADS":"PLAY");
        return;
    }
    scene_mode=0;ch_quiet();
    if(pad_mode){perf_set_mode(PERF_SINGLE);return;}
    perf_set_mode(PERF_CHORD);ch[0]=pad_mode=1;
    h1_toast("CHORD PADS");
}
static int goodSound(Sound37 *s){
    return s->inst<NINST&&s->ip.algo<NALGOS(s->inst);
}
static void leave37(int i){
    if(user37[i]){
        sound37(prior+i,i,1);user37[i]=0;
    }
}
// Factory algorithms and populated USER entries share one continuous selector.
static void preset37(int d){
    int i=st.inst,n=NALGOS(i),step=d>0?1:-1;
    int pos=user37[i]?n+user37[i]-1:st.ip[i].algo;
    Sound37 s;
    for(int k=0;k<n+8;k++){
        pos=(pos+step+n+8)%(n+8);
        if(pos<n){
            if(user37[i]){ch_quiet();leave37(i);perf_focus_view(perf_focus,1);}
            set_algo(pos);name_t=9;h1_toast(insts[i]->algo[pos]);return;
        }
        int j=pos-n;
        if(store37(8*i+j,&s,sizeof s,0)!=1||!goodSound(&s)||s.inst!=i)continue;
        if(!user37[i])sound37(prior+i,i,0);
        ch_quiet();sound37(&s,i,1);user37[i]=j+1;
        perf_focus_view(perf_focus,1);name_t=9;s.name[10]=0;
        char text[24];put_s(put_s(put_i(put_s(text,"U"),j+1)," "),s.name);
        h1_toast(text);return;
    }
}
static void recall37(int i){
    if(!(sceneBits&(1<<i))){h1_toast("EMPTY SCENE");return;}
    if(store37(120+i,&work,sizeof work,0)!=1||work.mode>2||work.focus>!!work.mode||
       !goodSound(work.part)||(work.mode&&!goodSound(work.part+1))||
       work.part[1].inst>=NINST||work.part[0].inst==work.part[1].inst||
       work.chord[1]>=4||work.chord[2]>=8||work.keys[0]>=12||work.keys[1]>=14||
       !chords_ok(&work.chords,work.extra)){h1_toast("SCENE ERROR");return;}
    if(needs_save)queue37();
    ch_quiet();cancel37();
    for(int j=0;j<NINST;j++)leave37(j);
    scene37=1;snapshot37(1);last_scene=i;
    perf_focus_view(perf_focus,1);name_t=9;
    work.part[0].name[10]=0;h1_toast(work.part[0].name);
}
static void lib_enter(int scene){
    if(!lib_open){cursor37=naming37=0;}
    lib_open=1;scene37=scene;index37=0;
    int n=scene?16:8;
    for(int i=0;i<n;i++){
        index37=i;
        if(slot37(0)<=0)break;
    }
    preview37();
}
static void commit37(void){
    if(available37<0)return;
    if(available37&&!confirm37){confirm37=1;status37="CONFIRM   BT";return;}
    if(!h1_silent()){status37="WAIT FOR SILENCE + BT";return;}
    if(needs_save)queue37();
    snapshot37(0);
    int rc=slot37(1);
    if(rc!=1){confirm37=0;status37=rc==-2?"NO FREE SECTOR":"SAVE FAILED";return;}
    if(scene37){sceneBits|=1<<index37;last_scene=index37;}
    else{
        int i=st.inst;
        if(!user37[i])sound37(prior+i,i,0);
        user37[i]=index37+1;
    }
    lib_open=0;name_t=9;
    toast(scene37?"SCENE ":"USER ",index37+1,1," SAVED",-1);
}
static int lib_button(int b,int down){
    if(!down)return 0;
    if(b<0||b>=H1_NBTN)return 1;
    btn_fired[b]=1;
    if(b==H1_BTN_HOME){lib_open=0;h1_toast("CANCELLED");}
    if(b==H1_BTN_SAVE)commit37();
    return 1;
}
static void lib_turn(int e,int d){
    if(!d)return;
    int step=d>0?1:-1;
    confirm37=0;status37=available37<0?"FLASH ERROR":0;
    if(e==H1_ENC_K1||e==H1_ENC_SELECT){lib_enter(d>0);return;}
    if(e==H1_ENC_K2||e==H1_ENC_PRESET){
        int n=scene37?16:8;
        index37=(index37+step+n)%n;preview37();
    }else if(e==H1_ENC_K3)cursor37=(cursor37+step+10)%10;
    else if(e==H1_ENC_K4){
        char *p=work.part[0].name+cursor37;
        int i=0,n=sizeof letters-1;
        while(i<n&&letters[i]!=*p)i++;
        *p=letters[(i+step+n)%n];
        naming37=1;
        for(int j=0;j<11;j++)draftName37[j]=work.part[0].name[j];
    }
}
static void lib_draw(void){
    char slot[20],caret[2]={0,0},old[24];
    put_s(put_i(put_s(slot,scene37?"SCENE ":"USER "),index37+1),scene37?" / 16":" / 8");
    fit_text(62,10,slot,16,112,1);
    fit_text(178,12,scene37?part_modes[perf_mode]:insts[st.inst]->name,13,100,.85f);
    g_rect(10,34,220,1,.5f);
    if(available37>0)put_s(put_s(old,"IN SLOT  "),savedName37);
    fit_text(120,43,confirm37?"OVERWRITE":available37>0?old:available37<0?"READ ERROR":"EMPTY SLOT",13,218,.85f);
    if(confirm37){
        fit_text(120,70,"CURRENT NAME",11,216,.75f);
        fit_text(120,99,savedName37,20,216,1);
        fit_text(120,130,"NEW NAME",11,208,.7f);
        fit_text(120,150,work.part[0].name,20,216,1);
    }else{
        fit_text(120,70,"NEW NAME",11,210,.75f);
        for(int i=0;i<10;i++){
            caret[0]=work.part[0].name[i];
            fit_text(21+i*22,90,caret,19,20,1);
            g_rect(12+i*22,115,18,i==cursor37?4:1,i==cursor37?1:.32f);
        }
        fit_text(120,132,"TYPE K5    SLOT PAD/K4/K6",11,218,.9f);
        fit_text(120,154,"CURSOR K7    LETTER K8",11,218,.9f);
    }
    g_rect(10,181,220,1,.55f);
    fit_text(120,190,status37?status37:available37?"REVIEW REPLACE   BT":"SAVE   BT",15,218,1);
    fit_text(120,216,"CANCEL   PATCH",12,218,.8f);
}
static int pad37(int key,int down){
    if(key<37){
        if(recording[key]){
            if(!down){
                eng_post_chord(0,recording[key]-1,0,0);recording[key]=0;
                if(!--recordCount){
                    if(!overflow37&&draft.n){
                        *selected()=draft;harmony[0]=0;queue37();h1_toast("CHORD PENDING");
                    }else h1_toast("MAX 5 CANCELLED");
                    cancel37();
                }
            }
            return 1;
        }
        if(armed37!=2||!down||key_down[key])return 0;
        int n=48+key+12*st.octave;
        if(n<0||n>127)return 1;
        recording[key]=n+1;recordCount++;ch_learn(n);
        if(!overflow37)eng_post_chord(1,n,ch[9],0);
        return 1;
    }
    int k=key-37;
    if(!down&&padHeld[k]){
        padHeld[k]=0;
        if(trigger==key){trigger=-1;if(!ch[7])ch_stop();}
        return 1;
    }
    if(!down||(!lib_open&&!scene_mode&&!pad_mode))return 0;
    if(padHeld[k])return 1;
    padHeld[k]=1;
    if(lib_open){
        if(scene37||k<8){index37=k;preview37();}
        return 1;
    }
    if(scene_mode){recall37(k);return 1;}
    if(k==8){
        if(armed37){cancel37();h1_toast("REC OFF");return 1;}
        ch_stop();ch[3]=draft.n=0;armed37=1;h1_toast("PICK PAD 1-8");
    }else if(k==9)ch_hold(!ch[7]);
    else if(k>=10&&k<14){
        cancel37();ch_stop();ch[1]=k-10;
        toast("BANK ",0,0,banks[ch[1]],-1);
    }else if(k==14){cancel37();ch_stop();h1_toast("CHORD STOP");}
    else if(k==15){mode37(1);}
    else if(armed37){
        if(!recordCount){
            ch[2]=k;armed37=2;draft.n=overflow37=0;
            h1_toast("PLAY 1-5 NOTES");
        }
    }else ch_play(k,key);
    return 1;
}
int smk_pad_state(int i){
    if(led_mode==4)return 0;
    if(lib_open){
        if(!scene37&&i>=8)return 0;
        return i==index37?5:scene37&&(sceneBits&(1<<i))?1:8;
    }
    if(scene_mode)return i==last_scene?6:(sceneBits&(1<<i))?1:0;
    if(pad_mode){
        if(i<8){
            if(armed37==2&&ch[2]==i)return (now/200)&1?4:0;
            return i==sounding?3:shape37(i)->n||harmony[0]?2:8;
        }
        if(i==8)return armed37?4:9;
        if(i==9)return ch[7]?5:8;
        if(i<14)return i-10==ch[1]?6:10;
        return i==14?9:7;
    }
    if(key_down[37+i])return 3;
    if(ch[0]&&i<7)return 2;
    return (h1_key_leds()>>i)&1;
}
static void reset37(void){
    for(int i=0;i<NINST;i++)user37[i]=0;
    for(int i=0;i<16;i++)padHeld[i]=0;
    for(int i=0;i<37;i++)recording[i]=0;
    for(int i=0;i<4;i++)eighth[i].n=0;
    pad_mode=scene_mode=lib_open=sceneBits=armed37=overflow37=dirty37=recordCount=0;
    last_scene=-1;
}

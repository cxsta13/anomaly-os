// SPDX-License-Identifier: GPL-3.0-only
void smk_setup(void){
    opt[OPT_BEND]=opt[OPT_WHEEL]=opt[OPT_PEDAL]=1;
}
void smk_wheel(int bend,int mod){
    for(int r=0;r<2;r++){
        bend_in[r]=bend_range?bend/(bend<0?8192.f:8191.f):0;
        wheel_in[r]=opt[OPT_WHEEL]?mod/127.f:0;
    }
}
static int lib_open;
void smk_focus(int b){if(lib_open)return;if(perf_mode)perf_set_focus(b);else h1_encoder(H1_ENC_PRESET,b?1:-1);}
void smk_fade(int bank,int i,int value){
    int v=(value*100+63)/127;
    uint8_t (*q)[4]=st.rack[st.inst];
    if(bank==1)perf_mix[i]=v;
    else if(bank==2){if(i==0)q[2][1]=v;if(i==1)q[2][2]=v;if(i==2)q[3][1]=v;if(i==3)q[3][2]=v;}
    else if(i<2)filter_cfg[st.inst][0][i]=v;
    else q[i][3]=v;
}
void smk_panic(void){ch_quiet();}
int smk_pad_state(int i){
    if(led_mode==4)return 0;
    if(key_down[37+i])return 3;
    if(ch[0]&&i<7)return 2;
    return (h1_key_leds()>>i)&1;
}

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
} Scene37;
typedef char fit37[(sizeof(Sound37)<=160&&sizeof(Scene37)<=640)?1:-1];
static Scene37 work;
static int scene37,index37,cursor37,save37,confirm37,available37,quick37;
static const char *status37;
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
    SYNC37(chord,ch);SYNC37(harm,harmony);SYNC37(chords,bank);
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
    confirm37=cursor37=0;status37=0;
    available37=slot37(0);
    if(available37<=0){
        for(unsigned i=0;i<sizeof work;i++)((uint8_t*)&work)[i]=0;
        char *p=put_i(put_s(work.part[0].name,scene37?"SCENE ":"USER "),index37+1);
        while(p<work.part[0].name+10)*p++=' ';
    }
    work.part[0].name[10]=0;
    if(available37<0)status37="FLASH ERROR";
}
static void lib_enter(int quick){
    page=PG_HOME;lib_open=1;quick37=quick;scene37=index37=save37=0;
    preview37();
    if(quick&&available37<=0){
        for(int i=1;i<8&&available37==0;i++){index37=i;preview37();}
        if(available37<=0){lib_open=0;set_algo(0);}
    }
}
static int valid37(void){
    if(scene37&&(work.mode>2||work.focus>!!work.mode||work.part[1].inst>=NINST||
       work.part[0].inst==work.part[1].inst||work.chord[1]>=4||work.chord[2]>=7||
       work.keys[0]>=12||work.keys[1]>=14))return 0;
    for(int r=0;r<1+(scene37&&work.mode);r++){
        Sound37 *s=&work.part[r];
        if(s->inst>=NINST||s->ip.algo>=NALGOS(s->inst)||(!scene37&&s->inst!=st.inst))return 0;
    }
    return 1;
}
static void execute37(void){
    if(available37<0)return;
    if(save37){
        if(available37&&!confirm37){confirm37=1;status37="OVERWRITE? BT AGAIN";return;}
        if(!h1_silent()){status37="WAIT FOR SILENCE + BT";return;}
        snapshot37(0);
        int rc=slot37(1);
        if(rc!=1){preview37();status37=rc==-2?"NO FREE SECTOR":"SAVE FAILED";return;}
        if(scene37)needs_save=0;
    }else{
        if(!available37||!valid37()){status37="NO VALID SOUND";return;}
        ch_quiet();snapshot37(1);
        perf_focus_view(perf_focus,1);
    }
    lib_open=0;name_t=9;h1_toast(save37?"SAVED":work.part[0].name);
}
static int lib_button(int b,int down){
    if(!down)return 0;
    
    btn_fired[b]=1;
    if(b==H1_BTN_HOME)lib_open=0;
    if(b==H1_BTN_SAVE)execute37();
    return 1;
}
static void lib_turn(int e,int d){
    status37=0;confirm37=0;
    int step=d>0?1:-1;
    if(e==H1_ENC_K1||e==H1_ENC_SELECT){scene37=d>0;index37=quick37=0;preview37();}
    else if(e==H1_ENC_K2||e==H1_ENC_PRESET){
        int n=scene37?16:8;
        do{
            index37+=step;
            if(quick37&&(index37<0||index37>=8)){lib_open=0;if(step>0)set_algo(0);return;}
            index37=(index37+n)%n;preview37();
        }while(quick37&&available37==0);
    }else if(e==H1_ENC_ALGO)save37=d>0;
    else if(e==H1_ENC_K3)cursor37=(cursor37+step+10)%10;
    else if(e==H1_ENC_K4){
        char *p=work.part[0].name+cursor37;
        int i=0,n=sizeof letters-1;
        while(i<n&&letters[i]!=*p)i++;
        *p=letters[(i+step+n)%n];save37=1;
    }
}
static void lib_draw(void){
    char title[36],caret[12];
    put_i(put_s(title,scene37?"SCENE  ":"USER  "),index37+1);
    fit_text(120,12,title,22,222,1);
    fit_text(120,45,scene37?"A + B":insts[st.inst]->name,13,220,.8f);
    for(int i=0;i<10;i++){
        caret[0]=work.part[0].name[i];caret[1]=0;
        fit_text(21+i*22,77,caret,19,20,1);
    }
    g_rect(12+cursor37*22,101,18,3,1);
    fit_text(120,116,status37?status37:available37?"STORED":"EMPTY",12,222,1);
    fit_text(120,144,save37?"BT   SAVE":"BT   LOAD",18,222,1);
    fit_text(120,177,"K3 ACTION   K4 SLOT",11,222,.85f);
    fit_text(120,196,"K5 BANK   K7 K8 NAME",11,222,.85f);
    fit_text(120,215,"PATCH EXIT",10,222,.75f);
}

// SPDX-License-Identifier: GPL-3.0-only
typedef struct {uint8_t num,channel,cc;} Binding;
typedef struct {Binding item[28];uint8_t channel,velocity;} Map28;
typedef struct {Map28 map[4];uint8_t list[16],eq[5],analog,which,tag;} Settings28;
typedef char settings_fit[sizeof(Settings28)<=640?1:-1];
static Settings28 cfg28;
static uint8_t sent28[53],chan28[53],kind28[53],knob28[4][8];
static int transpose28,edit28,next28,active28,notice28;
static const char *message28;
static const char *names28[]={"FM1","MAP B","MAP C","MAP D"};
static const char *fxnames28[]={"SWEEP","RESONANCE","TAPE","BIT CRUSH","ECHO","FEEDBACK","REVERB","PITCH DIVE"};
static Map28 *map28(void){return cfg28.map+cfg28.which;}
static void hint28(const char *s){message28=s;notice28=now+1600;h1_toast(s);}
static void start28(void){
    cfg28=(Settings28){0};cfg28.tag=28;
    for(int j=0;j<4;j++){
        Map28 *m=cfg28.map+j;
        m->velocity=127;m->channel=j;
        for(int i=0;i<28;i++){
            int cc=i<12;
            m->item[i]=(Binding){cc?16+i:36+i-12,j,cc};
            if(i<8)knob28[j][i]=64;
        }
    }
    for(int i=0;i<16;i++)cfg28.list[i]=i;
    for(int i=0;i<53;i++)sent28[i]=0;
    for(int i=0;i<37;i++)played28[i]=0;
    active28=-1;edit28=next28=screen28=midi28=fxmode28=live28=transpose28=0;
    message28=0;analog28=eq28[4]=0;eq28[0]=eq28[1]=eq28[3]=12;eq28[2]=50;
}
static void read28(void){
    Settings28 x;
    if(store37(137,&x,sizeof x,0)!=1||x.tag!=28||x.which>=4)return;
    for(int i=0;i<16;i++)if(x.list[i]>=16)return;
    for(int j=0;j<4;j++){
        if(x.map[j].channel>15||x.map[j].velocity>127)return;
        for(int i=0;i<28;i++)if(x.map[j].item[i].channel>15||x.map[j].item[i].num>127)return;
    }
    cfg28=x;
    for(int i=0;i<5;i++)eq28[i]=x.eq[i];
    analog28=x.analog;
}
static void write28(void){
    if(!h1_silent()){hint28("WAIT SILENCE");return;}
    for(int j=0;j<53;j++)if(sent28[j]){hint28("RELEASE NOTES");return;}
    for(int j=0;j<5;j++)cfg28.eq[j]=eq28[j];
    cfg28.analog=analog28;
    hint28(store37(137,&cfg28,sizeof cfg28,1)==1?"SETTINGS SAVED":"SAVE ERROR");
}
static void send28(int s,int a,int b){if(eng_midi_fn)eng_midi_fn(s,a,b);}
static void release28(int i){
    if(!sent28[i])return;
    int n=sent28[i]-1,c=chan28[i],cc=kind28[i];sent28[i]=0;
    for(int j=0;j<53;j++)if(sent28[j]==n+1&&chan28[j]==c&&kind28[j]==cc)return;
    send28((cc?176:128)+c,n,0);
}
static void panic28(void){
    for(int i=0;i<53;i++)release28(i);
    int c=map28()->channel;
    send28(224+c,0,64);send28(176+c,1,0);
    for(int j=0;j<16;j++)send28(176+j,123,0);
}
static void wheels28(int b,int m){
    int c=map28()->channel,v=iclamp(b+8192,0,16383);
    send28(224+c,v&127,v>>7);send28(176+c,1,m);
}
static void cc28(int i,int v){
    Binding x=map28()->item[i];send28(176+x.channel,x.num,v);
}
static void focus28(int b){
    int d=b?1:-1;
    if(midi28){
        panic28();cfg28.which=(cfg28.which+d+4)%4;
    }else if(screen28==4)next28=(next28+d+16)%16;
}
void enc28(int e,int d){
    if(!d)return;
    int k=e-4;
    if(screen28==1){
        uint8_t *p=knob28[cfg28.which]+e;
        *p=iclamp(*p+d,0,127);cc28(e,*p);edit28=e;
    }else if(screen28==2){
        Map28 *m=map28();Binding *x=m->item+edit28;
        if(e==0)m->velocity=iclamp(m->velocity+d,1,127);
        if(e==1)m->channel=iclamp(m->channel+d,0,15);
        if(e==2)edit28=iclamp(edit28+d,0,27);
        if(e==3&&edit28>=12){x->cc=d>0;if(x->cc&&x->num>119)x->num=119;}
        if(e==4)x->num=iclamp(x->num+d,0,x->cc?119:127);
        if(e==5)x->channel=iclamp(x->channel+d,0,15);
    }else if(screen28==3){
        if(k>=0)eq28[k]=iclamp(eq28[k]+d,0,k==2?100:24);
        if(e==3)analog28=iclamp(analog28+d,0,100);
    }else if(screen28==4){
        if(e==3)next28=iclamp(next28+d,0,15);
        if(e==4)cfg28.list[next28]=iclamp(cfg28.list[next28]+d,0,15);
    }
}
static void choose28(int p){
    int slot=cfg28.list[p];if(!(sceneBits&(1<<slot))){hint28("EMPTY SCENE");return;}
    recall37(slot);active28=p;next28=(p+1)%16;
}
static void close28(void){
    if(midi28)panic28();
    clear_wheels();midi28=screen28=0;page=PG_HOME;name_t=9;
    h1_toast("SYNTH");
}
static int button28(int b,int down){
    if(b<0||b>=H1_NBTN)return 0;
    if(!down)return 0;
    if(screen28){
        btn_fired[b]=1;
        if(b==H1_BTN_HOME){close28();return 1;}
        if(b==H1_BTN_SAVE){write28();return 1;}
        if(midi28){
            if(b==H1_BTN_EDIT){panic28();screen28=3-screen28;}
            if(b==H1_BTN_OCTUP||b==H1_BTN_OCTDN)transpose28=iclamp(transpose28+(b==H1_BTN_OCTUP?1:-1),-4,3);
            if(b==H1_BTN_PLAY){panic28();hint28("PANIC");}
        }else if(screen28==3&&b==H1_BTN_FX)eq28[4]^=1;
        else if(screen28==4&&b==H1_BTN_PLAY)choose28(next28);
        return 1;
    }
    if(!(btn_held&(1u<<H1_BTN_HOME)))return 0;
    if(b!=H1_BTN_SEL&&b!=H1_BTN_FX&&b!=H1_BTN_LFO&&b!=H1_BTN_OCTUP)return 0;
    btn_fired[b]=btn_fired[H1_BTN_HOME]=1;cancel37();
    live28=0;scene_mode=0;page=PG_HOME;name_t=9;
    if(b==H1_BTN_FX){
        fxmode28=!fxmode28;h1_toast(fxmode28?"PERFORM FX":"FX OFF");return 1;
    }
    fxmode28=0;message28=0;
    if(b==H1_BTN_SEL){
        ch_quiet();clear_wheels();macro_down=0;midi28=screen28=1;
    }else if(b==H1_BTN_LFO)screen28=4;
    else screen28=3;
    return 1;
}
typedef struct {int mask;const char *label;} Chord28;
static const Chord28 types28[]={
 {0x695,"13"},{0x691,"13"},{0x891,"MAJ7"},{0x491,"7"},{0x489,"MIN7"},{0x891|4,"MAJ9"},{0x495,"9"},{0x48d,"MIN9"},
 {0x91,""},{0x89,"MIN"},{0x49,"DIM"},{0x111,"AUG"},{0x85,"SUS2"},{0xa1,"SUS4"},
 {0x249,"DIM7"},{0x449,"MIN7b5"},{0x95,"ADD9"},{0x8d,"MINADD9"},{0x291,"6"},{0x289,"MIN6"},{0,0}};

static int recognizeRoot28(int *notes,int n){
    int base=(notes[0]+120)%12;
    for(int r=0;r<12;r++){
        int root=(base+r)%12,m=0;
        for(int j=0;j<n;j++)m|=1<<((notes[j]-root+240)%12);
        for(int j=0;types28[j].mask;j++)if(types28[j].mask==m){quality28=j;return root;}
    }
    quality28=-1;return base;
}
static void recognize28(int *notes,int n){
    if(n<3)return;
    int root=recognizeRoot28(notes,n),bass=(notes[0]+120)%12;
    char label[32],*q=label;
    if(quality28<0){
        for(int i=0;i<n&&i<5;i++){q=put_s(q,O_ROOT[(notes[i]+120)%12]);q=put_s(q," ");}
    }else{
        q=put_s(q,O_ROOT[root]);q=put_s(q,types28[quality28].label);
        if(root!=bass)q=put_s(put_s(q,"/"),O_ROOT[bass]);
    }
    // Use the internal label path. Port messages strip punctuation and uppercase flats.
    static const char *const flats[12]={0,"Db",0,"Eb",0,0,"Gb",0,"Ab",0,"Bb",0};
    if(quality28>=0&&flats[root]){
        q=put_s(put_s(q,root==bass?"  ":" "),flats[root]);
        q=put_s(q,types28[quality28].label);
        if(root!=bass)put_s(put_s(q,"/"),flats[bass]?flats[bass]:O_ROOT[bass]);
    }else if(quality28>=0&&root!=bass&&flats[bass]){
        q=put_s(put_s(q,"  "),O_ROOT[root]);
        q=put_s(q,types28[quality28].label);
        put_s(put_s(q,"/"),flats[bass]);
    }
    label[sizeof toast_s-1]=0;
    toast(label,0,0,0,-1);
}
static int note28(int key,int vel){
    if(midi28){
        if(!vel){release28(key);return 1;}
        if(screen28==2){if(key>=37)edit28=12+key-37;return 1;}
        if(sent28[key])return 1;
        Map28 *m=map28();Binding x=key>=37?m->item[12+key-37]:(Binding){48+key+12*transpose28,m->channel,0};
        if(x.num>127)return 1;
        kind28[key]=x.cc;chan28[key]=x.channel;sent28[key]=x.num+1;
        for(int j=0;j<53;j++)if(j!=key&&sent28[j]==sent28[key]&&chan28[j]==x.channel&&kind28[j]==x.cc)return 1;
        send28((x.cc?176:144)+x.channel,x.num,x.cc?127:iclamp((vel*m->velocity+63)/127,1,127));return 1;
    }
    if(key<37){
        played28[key]=vel!=0;
        if(vel&&!screen28&&!armed37){
            int chord[6],n=0;
            for(int j=0;j<37&&n<6;j++)if(played28[j]&&(perf_mode==PERF_CHORD||!ch[0]||j<5||j>11)){
                int v=lead_pitch(j,0);if(v>=0)chord[n++]=v;
            }
            recognize28(chord,n);
        }
        return 0;
    }
    int k=key-37;
    if(!vel&&k>=8&&(live28&(1u<<(k-8)))){live28&=~(1u<<(k-8));return 1;}
    if(!vel)return 0;
    if(screen28==4){choose28(k);return 1;}
    if(fxmode28&&k>=8){
        live28|=1u<<(k-8);h1_toast(fxnames28[k-8]);return 1;
    }
    return 0;
}
static int lights28(int i){
    if(midi28)return screen28==2&&edit28==i+12?5:sent28[37+i]?3:map28()->item[i+12].cc?6:1;
    if(screen28==4)return active28==i?6:i==next28?5:sceneBits&(1<<cfg28.list[i])?1:8;
    if(fxmode28&&i>=8)return live28&(1u<<(i-8))?5:2;
    if(pad_mode&&i<8)return sounding==i?3:shape37(i)->n?2:8;
    return key_down[37+i]?3:0;
}
static void row28(int y,const char *label,int value){
    char t[40];put_i(put_s(t,label),value);fit_text(120,y,t,15,216,1);
}
static void draw28(void){
    Map28 *m=map28();
    if(midi28){
        fit_text(120,10,screen28==1?"MIDI OUT":"MIDI MAP",21,220,1);
        fit_text(120,42,names28[cfg28.which],16,210,1);
        row28(68,"KEY CH ",1+m->channel);row28(90,"VELOCITY ",m->velocity);
        Binding x=m->item[edit28];
        row28(114,edit28<8?"KNOB ":edit28<12?"FADER ":"PAD ",edit28<8?edit28+1:edit28<12?edit28-7:edit28-11);
        row28(136,x.cc?"CC ":"NOTE ",x.num);row28(158,"OUT CH ",x.channel+1);
        if(screen28==1)row28(184,"OCT ",transpose28);
        else fit_text(120,184,"K3 PICK K5 NUM K6 CH",11,220,1);
    }else if(screen28==3){
        fit_text(120,14,eq28[4]?"EQ ON":"EQ BYPASS",20,220,1);
        row28(55,"K4 ANALOG ",analog28);row28(84,"K5 LOW ",eq28[0]-12);
        row28(109,"K6 MID ",eq28[1]-12);row28(134,"K7 HZ ",(int)(180*exp2fx(eq28[2]*.045f)));
        row28(159,"K8 HIGH ",eq28[3]-12);
        fit_text(120,187,"FX BYPASS",12,220,1);
    }else{
        fit_text(120,10,"SETLIST",21,220,1);
        row28(47,"CURRENT ",active28+1);row28(78,"NEXT ",next28+1);
        int j=cfg28.list[next28];row28(104,"K5 SCENE ",j+1);
        char name[11];
        if(store37(120+j,name,10,0)==1){name[10]=0;fit_text(120,137,name,16,210,1);}
        else fit_text(120,137,"EMPTY",16,210,1);
        fit_text(120,177,"K4 MOVE   PLAY GO",13,218,1);
    }
    fit_text(120,212,message28&&(int32_t)(notice28-now)>0?message28:"BT SAVE   PATCH EXIT",12,214,1);
}

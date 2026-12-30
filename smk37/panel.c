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
void smk_focus(int b){if(perf_mode)perf_set_focus(b);else h1_encoder(H1_ENC_PRESET,b?1:-1);}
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

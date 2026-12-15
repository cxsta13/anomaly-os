#ifndef ANOMALY_DSP_H
#define ANOMALY_DSP_H
#include <stdint.h>
#define AN_RATE 44100u
#define AN_FX_RATE 22050u
#define AN_DELAY_LEN 32768u
#define AN_DELAY_MAX_MS 1480
#define AN_REV_LEN 12000u
#define AN_BANK_SIZE 6
#define AN_SFX_COUNT 18
#define AN_ENGINE_COUNT 36
#define AN_VOICES 4
#define AN_CHROMA 18
#define AN_SURGE 12
#define AN_DIV_COUNT 14
#define AN_INSERT_LEN 1024
typedef struct {
 int16_t pitch,motion,depth,color,character,wave,blend,ratio;
 int16_t attack,decay,sustain,release,oneshot;
 int16_t shape,route,sync,lfo2rate,lfo2depth,lfo2shape,lfo2route,lfo2sync;
 int16_t time,feedback,mix,echo_sync,heads,wear,wow_amt,flutter_amt;
 int16_t verb,verbmix,verbdecay,verbtone,drive,noise;
 int16_t filter,resonance,envattack,envdecay,envsustain,envrelease,envamt,sub,glide;
 int16_t insert,insertamt,mod1src,mod1dst,mod1amt,mod2src,mod2dst,mod2amt;
 int16_t arpmode,arpdiv,arpgate,arpswing,arpoct,arpprob,arpratchet;
 int16_t perf1,perf2,perf3,perf4;
 int16_t rise,fall,impact,texture,rise_sync,fall_sync;
 int16_t wave2,osc2oct,detune,voicing,voice_mode,drift,fm,pwm_amt;
 int16_t colorfx,coloramt,motionfx,motionamt,motionrate,motionsync,decayfx,decayamt,echo_type,fxorder;
} AnParams;
enum { AN_PITCH_UP=1,AN_PITCH_DOWN=2,AN_FAST=4,AN_SLOW=8,AN_RING=16,AN_SH=32,AN_DRIVE=64,AN_THROW=128,AN_FREEZE=256,AN_CHAOS=512,AN_STOP=1024,AN_VERB_THROW=2048,AN_REVERSE=4096,AN_STUTTER=8192 };
enum { AN_PITCH=0,AN_RATE_MOD,AN_TONE,AN_AMP,AN_MORPH,AN_FEEDBACK,AN_REVMIX,AN_INSERT_AMT };
enum { AN_SINE=0,AN_TRI,AN_RAMP,AN_SQUARE,AN_HOLD,AN_RANDOM,AN_BERNOULLI,AN_CHAOTIC,AN_EXP,AN_BURST };
enum { AN_MAIN=0,AN_OSC,AN_ENV,AN_LFO1,AN_LFO2,AN_ECHO,AN_TAPE,AN_VERB,AN_DIRT,AN_CLOCK,AN_FILTER,AN_MODENV,AN_MATRIX1,AN_MATRIX2,AN_INSERT,AN_ARP,AN_ARP2,AN_SYSTEM,AN_PERF,AN_FAVORITES,AN_SAVEAS,AN_OSC2,AN_VOICE,AN_RISE_SYNC,AN_COLORFX,AN_MOTIONFX,AN_DECAYFX,AN_RACK,AN_PAGE_COUNT };
typedef struct {
 uint32_t phase,phase2,phase3,inc,target,inc2,target2,age,left;
 int32_t env,goal,step,filter_env,lp[4];
 uint8_t note,velocity,gate,stage,filter_stage;
} AnVoice;
typedef struct {
 int16_t delay[AN_DELAY_LEN],rev[AN_REV_LEN],insertbuf[AN_INSERT_LEN];
 AnParams p;
 uint32_t phase,phase2,lfo,lfo2,wow,flutter,rng,inc,inc2,target_inc,target_inc2,write,delay_q8,delay_goal,age;
 uint32_t env_left;int32_t env_step,env_q16,env_goal;
 int32_t env,lp1,lp2,tape_lp,tape_dc,hold,hold2,rand_smooth,rand_smooth2,level,velocity,mod_delay,filter_k,drive,mix_q15,fb_q15,output_gain;
 int32_t tone,amp,morph,pwm,noise_value,previous_dry,wet,wet_previous,rev_wet,rev_previous,rev_lp[4];
 uint16_t rev_pos[6],mods;
 uint16_t bpm; uint8_t master,engine,gate,active,tape,subtick,stage,fx_half,rev_type;
 int16_t note,pressure,anomaly,anomaly_target;
 int32_t modenv,filter2a,filter2b,insert_hold,insert_lp,allpass[4],rev_side,rev_side_previous,stereo_side;
 int32_t insert_amount,verb_amount;
 uint32_t inswrite,insphase,inscount,reverse_pos,modenv_age,phase3;
 uint8_t modstage;
 AnVoice voices[AN_VOICES];
 uint32_t voice_clock,surge_pos,surge_release,surge_rise_samples,surge_fall_samples,motion_phase;
 int32_t surge_energy,surge_start,surge_hit,synth_cents,synth_tone,chorus_side,decay_lp,decay_dc,squash_env;
 uint8_t surge_stage;

} AnDSP;
extern const AnParams an_presets[AN_ENGINE_COUNT];
extern const char *const an_names[AN_ENGINE_COUNT],*const an_families[6];
extern const char *const an_perfnames[14];
extern const uint16_t an_perfmasks[14];
extern const char *const an_pages[AN_PAGE_COUNT],*const an_divisions[AN_DIV_COUNT],*const an_shapes[10],*const an_routes[8],*const an_verbs[4],*const an_inserts[13],*const an_arpnames[6];
void an_init(AnDSP *d);
void an_select(AnDSP *d,int engine);
void an_trigger(AnDSP *d,int engine,int velocity);
void an_release(AnDSP *d);
void an_note_on(AnDSP*d,int note,int velocity);
void an_note_off(AnDSP*d,int note);
void an_all_off(AnDSP*d);
int an_duration_ms(const AnDSP*d,int ms,int sync);
int an_family(int patch);
int an_first(int family);
int an_count(int family);
void an_panic(AnDSP *d);
void an_sanitize(AnParams *p);
int an_delay_ms(const AnDSP *d);
int16_t an_sample(AnDSP *d);
void an_audio(AnDSP *d,int16_t *stereo,uint32_t frames);
const char *an_param_name(int page,int k,int engine);
void an_param_text(const AnDSP*d,int page,int k,char *out);
void an_edit(AnDSP*d,int page,int k,int delta);
void an_mutate(AnParams*p,uint32_t*seed,int strong);
#endif

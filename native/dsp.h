#ifndef ANOMALY_DSP_H
#define ANOMALY_DSP_H
#include <stdint.h>
#define AN_RATE 44100u
#define AN_FX_RATE 22050u
#define AN_DELAY_LEN 32768u
#define AN_DELAY_MAX_MS 1480
#define AN_REV_LEN 12000u
#define AN_BANK_SIZE 6
#define AN_ENGINE_COUNT 12
/* Every preset has independent settings; p.pitch is Hz, rates are 0.1 Hz.
   sync=0 free, 1..7 rhythmic divisions. All times in ms. */
typedef struct {
 int16_t pitch,motion,depth,color,character,wave,blend,ratio;
 int16_t attack,decay,sustain,release,oneshot;
 int16_t shape,route,sync,lfo2rate,lfo2depth,lfo2shape,lfo2route,lfo2sync;
 int16_t time,feedback,mix,echo_sync,heads,wear,wow_amt,flutter_amt;
 int16_t verb,verbmix,verbdecay,verbtone,drive,noise;
} AnParams;
enum { AN_PITCH_UP=1,AN_PITCH_DOWN=2,AN_FAST=4,AN_SLOW=8,AN_RING=16,AN_SH=32,AN_DRIVE=64,AN_THROW=128,AN_FREEZE=256,AN_CHAOS=512,AN_STOP=1024 };
enum { AN_PITCH=0,AN_RATE_MOD,AN_TONE,AN_AMP,AN_MORPH };
enum { AN_SINE=0,AN_TRI,AN_RAMP,AN_SQUARE,AN_HOLD,AN_RANDOM };
enum { AN_MAIN=0,AN_OSC,AN_ENV,AN_LFO1,AN_LFO2,AN_ECHO,AN_TAPE,AN_VERB,AN_DIRT,AN_CLOCK,AN_PAGE_COUNT };
typedef struct {
 int16_t delay[AN_DELAY_LEN],rev[AN_REV_LEN];
 AnParams p;
 uint32_t phase,phase2,lfo,lfo2,wow,flutter,rng,inc,inc2,target_inc,target_inc2,write,delay_q8,delay_goal,age;
 uint32_t env_left;int32_t env_step,env_q16,env_goal;
 int32_t env,lp1,lp2,tape_lp,tape_dc,hold,hold2,rand_smooth,rand_smooth2,level,velocity,mod_delay,filter_k,drive,mix_q15,fb_q15,output_gain;
 int32_t tone,amp,morph,pwm,noise_value,previous_dry,wet,wet_previous,rev_wet,rev_previous,rev_lp[4];
 uint16_t rev_pos[6],mods;
 uint16_t bpm; uint8_t master,engine,gate,active,tape,subtick,stage,fx_half,rev_type;
} AnDSP;
extern const AnParams an_presets[AN_ENGINE_COUNT];
extern const char *const an_names[AN_ENGINE_COUNT];
extern const char *const an_pages[AN_PAGE_COUNT];
extern const char *const an_divisions[8];
extern const char *const an_shapes[6];
extern const char *const an_routes[5];
extern const char *const an_verbs[4];
void an_init(AnDSP *d);
void an_select(AnDSP *d,int engine);
void an_trigger(AnDSP *d,int engine,int velocity);
void an_release(AnDSP *d);
void an_panic(AnDSP *d);
void an_sanitize(AnParams *p);
int an_delay_ms(const AnDSP *d);
int16_t an_sample(AnDSP *d);
void an_audio(AnDSP *d,int16_t *stereo,uint32_t frames);
/* One source of truth for UI and controls. */
const char *an_param_name(int page,int k,int engine);
void an_param_text(const AnDSP*d,int page,int k,char *out);
void an_edit(AnDSP*d,int page,int k,int delta);
#endif

#ifndef ANOMALY_DSP_H
#define ANOMALY_DSP_H
#include <stdint.h>
/* Portable monophonic core: 44.1 kHz, int16 delay, fixed-point audio. */
#define AN_RATE 44100u
#define AN_DELAY_MAX_MS 1000
#define AN_DELAY_LEN 45056u
#define AN_ENGINE_COUNT 6
typedef struct { int16_t pitch, motion, depth, color, character, time, feedback, mix, master; } AnParams;
/* Pitch: semitones; motion: tenths of a Hz; other controls: percent except time ms. */
enum { AN_PITCH_UP=1,AN_PITCH_DOWN=2,AN_FAST=4,AN_SLOW=8,AN_RING=16,AN_SH=32,AN_DRIVE=64,AN_THROW=128,AN_FREEZE=256,AN_CHAOS=512,AN_STOP=1024 };
typedef struct {
    int16_t delay[AN_DELAY_LEN]; /* 88 KiB */
    AnParams p;
    uint32_t phase,phase2,lfo,wow,flutter,rng,inc,inc2,write,delay_q8,age;
    int32_t env,env_target,one_amp,lp1,lp2,tape_lp,tape_dc,hold,level,velocity,mod_delay,filter_k,resonance,drive,mix_q15,fb_q15,output_gain;
    int32_t shape,amp,instant_freq,pitch_env,noise,modmask;
    uint16_t mods;
    uint8_t engine,gate,active,tape,subtick,hold_type;
} AnDSP;
extern const AnParams an_presets[AN_ENGINE_COUNT];
extern const char *const an_names[AN_ENGINE_COUNT];
void an_init(AnDSP *d);
void an_trigger(AnDSP *d,int engine,int velocity);
void an_release(AnDSP *d);
void an_panic(AnDSP *d);
int16_t an_sample(AnDSP *d);
void an_audio(AnDSP *d,int16_t *stereo,uint32_t frames);
#endif

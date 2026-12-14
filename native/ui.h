#ifndef ANOMALY_UI_H
#define ANOMALY_UI_H
#include <stdint.h>
#include "dsp.h"
/* Draw interface; hardware can stream rectangles without a framebuffer. */
typedef void (*AnRect)(int x,int y,int w,int h,uint16_t rgb565);
typedef struct { const AnDSP *dsp; const char *name; int slot; int latch; int tape; uint16_t mods; uint32_t ms; int page,bank,arp; uint32_t arpstep; int octave,fav,savebank,saveslot,evolve; } AnView;
void an_draw(AnRect rect,const AnView*v,int full);
#endif

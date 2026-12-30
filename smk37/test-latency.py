"""Inject a key at each possible LCD line; use the actual port functions with fake DMA."""
from pathlib import Path
import subprocess, tempfile
s=Path(__file__).with_name('port.c').read_text()
def body(name):
 start=s.index('static void '+name+'(')
 return s[start:s.index('\n}',start)+2]
test=r'''
#include <stdint.h>
#include <assert.h>
#include <stdio.h>
static uint16_t pal[256];
static uint8_t screen[240*240];
static int smk_lost,midi_in_overflow,smk_extq_r,smk_extq_w,mi_r,mi_w,fm1_ms;
static int row,inject,pending,served;
static const void *active;
static const uint16_t *h1_palette(void){return pal;}
static const uint8_t *h1_panel(void){return screen;}
static int smk_extkey_take(void){int e=pending;pending=-1;return e;}
static void smk_note(int k,int v){assert(k==18&&v==105);served=row;}
static void smk_panic(void){assert(0);}
static void usb_notes37(void){}
static void performance_tick(int t){}
static void lcd_window(int x,int y,int w,int h){}
static void lcd_sync(void){active=0;}
static void lcd_data(const void *buf,int len){
 assert(buf!=active&&len==480);
 active=buf;
 if(++row==inject)pending=(18<<8)|105;
}
'''
test+=body('notes37')+'\n'+body('blit37')+r'''
int main(void){
 for(inject=1;inject<=240;inject++){
   row=0;served=-1;pending=-1;
   blit37(0,0,240,240);
   assert(row==240 && served==inject && active==0);
 }
 puts("240 LCD positions: note serviced before next row submission, DMA buffers alternate");
}
'''
with tempfile.TemporaryDirectory() as folder:
 exe=Path(folder)/'timing'
 subprocess.run(['cc','-std=c99','-x','c','-','-o',str(exe)],input=test,text=True,check=True)
 subprocess.run([str(exe)],check=True)

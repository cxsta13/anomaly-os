# SPDX-License-Identifier: GPL-3.0-only
# Run inside genkigenki/Felucca b67312cd, passing the patched H1 directory.
import sys,shutil
from pathlib import Path as P
here=P(__file__).resolve().parent
core=P('firmware/anomaly')
shutil.copytree(P(sys.argv[1])/'core',core,dirs_exist_ok=True)
src=P('firmware/src')
def cut(s,a,b):return s[s.index(a):s.index(b,s.index(a))]
main=(src/'main.c').read_text()
audio=(src/'audio.c').read_text()
ota=(src/'ota_hw.c').read_text()
storage=(src/'storage_hw.c').read_text()
head=(src/'felucca.c').read_text().split('#include "felucca_tables.h"')[0]
assert '#include "smk_input.h"' in head
parts=[head, '#define RING_PUBLISH() __asm__ volatile("" ::: "memory")','\n'.join((src/'core.h').read_text().splitlines()[389:391]),  '#include "h1.h"\n#include "libc.c"\n#include "lcd.c"\n#define HALF_FRAMES 256u\n#include "usb.c"',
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
edit(u,'53+key+12*st.octave','smk_pitch(key)+12*st.octave')
edit(u,'static int ch_input(', 'static int smk_pitch(int key){return key<37?48+key:53+key-37;}\nstatic int ch_input(')
old=cut(u.read_text(),'SMALL void h1_key(', 'static uint32_t clock_at')
edit(u,old,old.replace('h1_key(int key, int down)','smk_note(int key,int velocity)').replace('if (key < 0 || key >= H1_NKEYS)','int down=velocity>0; if(key<0||key>=53)').replace('53 + key +','smk_pitch(key) +').replace('KEYVEL[opt[OPT_KEYVEL]]','velocity'))
edit(u,'set_instrument(((st.inst + d) % NINST + NINST) % NINST);','''{
            static const uint8_t order[]={0,10,1,2,3,4,5,6,8,9,11,13,7,15,12,14};
            int j=0;while(j<15&&order[j]!=st.inst)j++;
            set_instrument(order[(j+d)&15]);
        }''')
u.write_text(u.read_text()+'\n'+(here/'panel.c').read_text())
ld=P('firmware/app.ld')
edit(ld,'LENGTH = 72K','LENGTH = 92K')
edit(ld,'0x01C1A000, LENGTH = 0x5A000','0x01C1F000, LENGTH = 0x55000')
p=P('tools/build.py')
edit(p,'FW / "src" / "felucca.c", "-o"', 'FW / "src" / "anomaly37.c", "-o"')
edit(p,'flags.append(f\'-DFELUCCA_ID=', 'flags.extend(["-Ifirmware/anomaly","-DH1_DEVICE=1",\'-DH1_RELEASE="0.22.0-test"\'])\n    flags.append(f\'-DFELUCCA_ID=')
edit(p,'           cmain)', '''           cmain, *(("cc",*flags,"-c",f,"-o",OUT/("a_"+f.stem+".o")) for f in sorted((FW/"anomaly").glob("*.c"))))''')
edit(p,'OUT / "felucca.o", "-o", elf)', 'OUT / "felucca.o", *sorted(OUT.glob("a_*.o")), "-o", elf)')
edit(p,'if not (FW / "engines" / "src" / "felucca_engine.h").exists():','if not (FW / "anomaly" / "h1.h").exists():')
edit(p,'ex.submit(generate)','ex.submit(lambda: None)')
edit(p,'"smk37": "felucca-smk37"','"smk37": "anomaly-smk37-pro-0.22.0-test"')
edit(p,'PRODUCT = fm1pkg_make.BOARDS[BOARD][2]', 'assert BOARD=="smk37" and model=="pro"\n    PRODUCT = "SMK-37 Pro_922"')
# Distinguish the application from the upstream board firmware. Keep the updater identity.
edit(src/'usb.c',"{16, 3, 'F', 0, 'e', 0, 'l', 0, 'u', 0, 'c', 0, 'c', 0, 'a', 0}", "{24, 3, 'A',0,'N',0,'O',0,'M',0,'A',0,'L',0,'Y',0,' ',0,'S',0,'M',0,'K',0}")
edit(u,'needs_save?" WAIT SILENCE"', 'needs_save?" SESSION"')
# Match H1's AC79 hardware floating point ABI for the application only.
edit(p,'flags.extend(["-Ifirmware/anomaly"', 'flags.extend(["-mcpu=r3","-mfprev1","-ffp-contract=off","-Ifirmware/anomaly"')
edit(p,'("common/bin/objdump", "-d",', '("common/bin/objdump", "-d", "-mcpu=r3",')

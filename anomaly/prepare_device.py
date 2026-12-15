import re,sys
from pathlib import Path
root=Path(sys.argv[1]).resolve()
p=root/'app/fm1.toml'; s=p.read_text()
repl={'name':'anomaly','id_prefix':'FM-1_482','usb_manufacturer':'ANOMALY','usb_product':'ANOMALY FM-1','title':'ANOMALY OS','tagline':'Vintage performance synth and sound effects','repo':'https://github.com/cxsta13/anomaly-os','author':'Cxsta (ANOMALY); Jake Handy (H1 core)','description':'Fifteen vintage synth and sound effect engines for live performance.','install':'https://github.com/cxsta13/anomaly-os/tree/h1-vintage','site':'https://github.com/cxsta13/anomaly-os','credits':'Based on H1 by Jake Handy (MIT), fm1-base by Charles Vestal and felucca-bsp.'}
for k,v in repl.items(): s=re.sub(r'^'+k+r'\s*=.*$', k+' = "'+v+'"',s,flags=re.M)
# two-channel audio is enough for performance, removes 8-channel stem buffers/USB bandwidth.
s=re.sub(r'^usb_audio_channels\s*=.*$', 'usb_audio_channels = 2',s,flags=re.M)
# compact boot sections as supported by the pinned base.
if not re.search(r'^boot_pack\s*=',s,re.M):s+='\nboot_pack = true\n'
p.write_text(s)
p=root/'app/app.h'; p.write_text(p.read_text().replace('#define APP_NAME "h1"','#define APP_NAME "ANOMALY"'))
# Original h1 state storage is still used; state magic already differentiates ANOMALY.
# Do not write stem buffers if the hardware has only the master stereo USB channels.
p=root/'app/app.c'; s=p.read_text(); s=re.sub(r'^\s*h1_stems\(plat_usb_ch, PLAT_USB_CH_STRIDE\);[^\n]*','\n    h1_stems(0, 0); /* stereo USB mix only */',s,flags=re.M)
p.write_text(s)

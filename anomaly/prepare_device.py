"""Hardware-only preparation of ANOMALY, without changing browser assets or synth presets."""
import base64, gzip, io, os, re, sys
from pathlib import Path
from PIL import Image
root=Path(sys.argv[1]).resolve()
data=gzip.decompress(base64.b64decode((root/'anomaly/artpack.b64').read_text()))
assert len(data)==15*(93+240*240)
size=int(os.environ.get('ANOMALY_ART_SIZE','120'))
assert size in (80,120,160)
pals=[]; rows=[]; streams=[]
for i in range(15):
    raw=data[i*57693:(i+1)*57693]
    p=Image.frombytes('P',(240,240),raw[93:])
    p.putpalette(list(raw[:93])+[0]*(768-93))
    p=p.convert('RGB').resize((size,size),Image.Resampling.LANCZOS).quantize(colors=16,method=Image.Quantize.MEDIANCUT,dither=Image.Dither.NONE)
    palette=p.getpalette()[:48]
    dark=min(range(16),key=lambda k:sum(palette[3*k:3*k+3]))
    palette[3*dark:3*dark+3]=[0,0,0]
    pals.append(palette+[0]*(93-48))
    pix=p.tobytes(); offsets=[]; stream=[]
    for y in range(size):
        row=pix[y*size:(y+1)*size]; offsets.append(len(stream))
        j=0; check=[]
        while j<size:
            k=j+1
            while k<size and k-j<16 and row[k]==row[j]: k+=1
            stream.append(((k-j-1)<<4)|row[j])
            check.extend([row[j]]*(k-j)); j=k
        assert bytes(check)==row
    assert len(stream)<65536
    streams.append(stream); rows.append(offsets)
with (root/'core/art_data.h').open('w') as f:
    f.write(f'#define ART_SIZE {size}\n')
    f.write('static const uint8_t art_pal[15][31][3]={\n')
    for p in pals: f.write('{'+','.join('{%d,%d,%d}'%tuple(p[j:j+3]) for j in range(0,93,3))+'},\n')
    f.write('};\nstatic const uint16_t art_rows[15][ART_SIZE]={\n')
    for row in rows:f.write('{'+','.join(map(str,row))+'},\n')
    f.write('};\n')
    for i,s in enumerate(streams):
        f.write(f'static const uint8_t art_{i}[]={{\n')
        for j in range(0,len(s),120): f.write(','.join(map(str,s[j:j+120]))+',\n')
        f.write('};\n')
    f.write('static const uint8_t *const art_pixels[15]={'+','.join(f'art_{i}' for i in range(15))+'};\n')
print('Artwork: '+str(size)+'x'+str(size)+', '+str(sum(map(len,streams))+size*15*2+15*93)+' bytes (all 15 engines)')
a=root/'core/art.c'; s=a.read_text()
if 'uint8_t decoded[ART_SIZE]' not in s:
    s=s.replace('const uint8_t *pixels=art_pixels[inst];','const uint8_t *pixels=art_pixels[inst];\n    uint8_t decoded[ART_SIZE]; int lastrow=-1;')
    s=s.replace('uint8_t *row=g_fb+y*240;', '''if(sy>=0&&sy<240){
            int srcrow=sy*ART_SIZE/240;
            if(srcrow!=lastrow){
                const uint8_t *r=pixels+art_rows[inst][srcrow];
                int pos=0;
                while(pos<ART_SIZE){uint8_t b=*r++;int len=(b>>4)+1; while(len--&&pos<ART_SIZE)decoded[pos++]=b&15;}
                lastrow=srcrow;
            }
        }
        uint8_t *row=g_fb+y*240;''',1)
    s=s.replace('pixels[sy*240+sx]+1','decoded[sx*ART_SIZE/240]+1')
    assert 'decoded[sx*ART_SIZE/240]' in s
    a.write_text(s)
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

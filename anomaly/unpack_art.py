from pathlib import Path
import gzip,base64
root=Path(__file__).resolve().parent
data=gzip.decompress(base64.b64decode((root/'artpack.b64').read_text()))
assert len(data)==15*(31*3+240*240)
with (root.parent/'core'/'art_data.h').open('w') as f:
    f.write('/* Generated from the approved ANOMALY OS artwork pack. */\n')
    f.write('static const uint8_t art_pal[15][31][3]={\n')
    for i in range(15):
        p=data[i*57693:i*57693+93]
        f.write('{'+','.join('{%d,%d,%d}'%tuple(p[j:j+3]) for j in range(0,93,3))+'},\n')
    f.write('};\nstatic const uint8_t art_pixels[15][240*240]={\n')
    for i in range(15):
        pix=data[i*57693+93:(i+1)*57693]
        f.write('{\n')
        for j in range(0,len(pix),120):f.write(','.join(map(str,pix[j:j+120]))+',\n')
        f.write('},\n')
    f.write('};\n')

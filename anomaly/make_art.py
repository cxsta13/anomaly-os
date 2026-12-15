# Reproducibly converts the approved original paintings to 240x240 indexed assets.
from pathlib import Path
import gzip, base64
from PIL import Image, ImageChops
NAMES=['Gravador Vintage em Aura Estelar','Planeta Lunar em Órbita Dourada','Átomo em Explosão Amarela','Fantasma Detetive Sob a Lua Amarela','Globo de Plasma Retrô em Estilo Quadrinhos','Ameba Mutante em Explosão Amarela','Olho Mecânico em Mola Retrô','Forno Industrial Derretendo Metal','Gato quântico na câmara experimental','Gota tóxica de sorriso torto','Máscara ancestral de bronze e âmbar','Cabeça robótica cromada, metade derretida','Som Psicodélico em Explosão Retro','Foguete psicodélico em ascensão','Disco voador com olho oculto']
root=Path(__file__).resolve().parent
all_data=bytearray()
for n in NAMES:
    im=Image.open(root.parent.parent/'art_new'/f'{n}.png').convert('RGB')
    mask=im.convert('L').point(lambda v:255 if v>18 else 0)
    box=mask.getbbox()
    im=im.crop(box)
    im.thumbnail((228,228),Image.Resampling.LANCZOS)
    canvas=Image.new('RGB',(240,240))
    canvas.paste(im,((240-im.width)//2,(240-im.height)//2))
    # 31 image colours + dedicated bezel black; reserve extra palette indices for UI overlays.
    q=canvas.quantize(colors=31,method=Image.Quantize.MEDIANCUT,dither=Image.Dither.NONE)
    pal=q.getpalette()[:93]
    darkest=min(range(31),key=lambda i:sum(pal[3*i:3*i+3]))
    pal[darkest*3:darkest*3+3]=[0,0,0]
    all_data.extend(pal)
    all_data.extend(q.tobytes())
    q.convert('RGB').save(root.parent/'build'/('art-'+str(len(all_data)//57693)+'.png'))
(root/'artpack.b64').write_text(base64.b64encode(gzip.compress(all_data,compresslevel=9,mtime=0)).decode())

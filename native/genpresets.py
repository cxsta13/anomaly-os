"""Factory patches: original procedural synth parameters. 11 families x 6."""
from pathlib import Path
groups=[
("DUB","CLASSIC,WAIL,PULSE,SWEEP,TRILL,UNSTABLE"),
("COSMIC","DEATH RAY,UFO,BLASTER,ABDUCTION,METEOR,WARP"),
("SIGNAL","SHORTWAVE,RADAR,BEACON,STATIC,INTERCEPT,NUMBERS"),
("MACHINE","TURBINE,HYDRAULIC,SERVO,PISTON,METAL,ENGINE"),
("GLITCH","CORRUPT,OVERLOAD,STUTTER,CRASH,ERROR,CIRCUIT"),
("VOID","ABYSS,PHANTOM,GRAVITY,EROSION,ECLIPSE,GHOST"),
("IMPACT","SHOCKWAVE,BURST,DISCHARGE,IMPLOSION,WHOOSH,THUNDER"),
("BIO","CREATURE,SWARM,BREATH,GROWL,PARASITE,MUTATION"),
("ANALOG","VINTAGE LEAD,MONO BASS,SOFT TRIANGLE,ELECTRIC PULSE,DETUNED SAW,RESONANT KEYS"),
("ETHEREAL","CELESTIAL,GLASS,AURORA,NEBULA,LUCID,MIRAGE"),
("EXPERIMENTAL","FRACTURE,MUTATION,POLTERGEIST,QUASAR,ENTROPY,PARADOX")]
# Each tuple sets pitch, rate (0.1Hz), depth, shape, wave, blend, ratio,
# env A,D,S,R, noise, cutoff, resonance, character, insert type and amount.
rows=[
[(610,31,66,3,75,0,100,4,100,100,125,6,67,12,48,0,0),(470,9,86,1,75,0,100,14,100,100,190,5,64,18,58,0,0),(780,49,25,3,80,0,100,3,100,100,100,4,72,8,35,0,0),(385,7,92,2,75,0,100,9,100,100,180,6,67,18,64,0,0),(890,89,44,0,80,0,100,4,100,100,100,5,75,8,45,0,0),(520,24,77,5,76,0,100,8,100,100,200,8,58,16,68,0,0)],
[(980,12,91,2,65,55,171,6,460,0,180,6,65,20,55,0,0),(360,27,63,0,35,37,101,35,150,85,300,5,59,16,40,8,25),(1380,44,78,2,72,45,240,2,120,0,80,9,82,18,80,1,35),(520,7,55,0,20,54,151,280,400,80,550,7,45,35,71,8,44),(1850,18,82,2,50,30,199,8,580,0,400,30,63,26,75,0,0),(230,17,100,5,48,45,137,60,250,85,300,8,54,42,65,2,28)],
[(1150,13,29,5,72,22,137,6,120,90,160,73,47,65,60,0,0),(760,20,18,3,5,14,200,6,100,95,80,7,66,32,54,0,0),(960,8,8,3,8,9,200,4,100,100,120,4,65,20,32,0,0),(420,75,75,4,85,26,231,6,110,100,90,95,56,48,70,0,0),(380,36,46,4,77,42,161,5,140,80,130,45,42,56,70,3,50),(720,14,24,4,44,21,203,6,140,80,140,28,51,48,64,4,52)],
[(72,7,23,0,90,66,187,180,260,90,520,22,58,33,65,5,30),(140,4,62,1,60,42,151,90,240,80,240,65,42,49,75,5,42),(280,40,68,1,50,45,201,4,130,85,100,12,61,42,70,0,0),(105,62,25,3,75,48,223,4,130,90,95,36,59,35,84,5,35),(650,9,17,0,22,55,271,4,220,0,450,8,71,44,80,6,45),(55,29,22,0,65,39,203,80,120,100,300,22,45,25,55,1,22)],
[(350,81,45,4,77,45,173,3,180,80,95,20,65,20,70,3,68),(160,120,56,5,95,51,253,4,180,90,90,40,70,32,85,1,70),(480,58,15,3,70,30,201,3,120,100,65,8,72,16,62,9,80),(740,95,95,4,95,60,221,2,220,0,260,65,71,35,82,4,60),(1220,110,65,4,45,41,301,3,120,90,60,20,74,30,74,3,60),(92,19,66,5,72,52,177,10,240,80,160,38,49,43,84,2,55)],
[(67,3,16,0,20,50,101,600,620,90,1200,9,32,20,48,8,36),(190,5,22,5,8,65,151,400,800,85,1550,18,45,46,40,10,32),(46,4,11,1,59,68,151,450,550,90,1000,16,34,30,65,0,0),(125,6,38,5,73,44,137,380,650,75,1100,46,28,36,52,5,34),(95,2,10,0,32,63,99,900,700,95,1800,4,38,13,45,10,28),(280,3,20,0,5,54,201,560,620,80,1700,7,48,33,70,7,28)],
[(94,16,38,2,42,55,130,2,200,0,520,48,72,28,65,0,0),(360,37,50,2,65,44,190,2,70,0,180,37,82,21,77,1,35),(1500,48,70,4,77,38,231,2,120,0,330,55,77,26,85,3,28),(560,12,88,2,46,54,150,8,380,0,500,33,57,44,70,7,40),(280,11,75,2,18,33,135,180,500,0,350,87,67,38,60,0,0),(58,9,17,5,32,40,137,3,560,0,1100,68,42,25,62,0,0)],
[(122,14,23,5,75,50,173,45,210,90,300,25,46,66,71,0,0),(230,84,28,5,49,62,301,12,190,90,270,24,63,50,64,2,22),(88,5,5,1,16,25,151,220,260,85,520,85,49,54,45,0,0),(78,21,21,5,68,60,151,50,230,100,260,19,38,57,82,1,20),(370,57,57,4,45,50,231,18,110,80,280,28,62,63,69,5,22),(156,31,45,5,70,64,192,35,220,85,450,51,51,68,88,8,34)],
[(220,45,2,0,54,40,100,12,190,82,160,2,61,25,48,0,0),(220,4,0,0,62,30,50,3,120,75,140,2,44,24,60,0,0),(220,6,1,0,25,16,100,18,230,85,240,1,75,5,20,0,0),(220,28,1,0,75,35,100,8,130,78,160,2,60,30,60,0,0),(220,15,2,0,50,55,101,10,250,85,230,2,65,18,45,8,20),(220,22,0,0,58,20,200,4,480,0,250,2,45,53,40,0,0)],
[(220,4,1,0,10,48,101,420,550,90,1200,2,66,12,30,10,20),(220,8,1,0,2,52,200,4,680,0,950,1,83,18,48,0,0),(220,5,2,1,28,55,99,350,450,85,1050,4,62,18,42,8,32),(220,3,2,5,35,62,101,500,580,90,1400,7,43,25,52,10,30),(220,8,0,0,15,43,200,8,300,30,950,2,68,10,41,7,18),(220,5,2,0,8,60,151,280,520,80,1500,3,51,30,64,8,30)],
[(220,15,4,5,75,62,173,8,200,75,350,6,62,25,70,3,35),(220,21,5,5,45,55,231,18,240,80,420,10,51,39,78,2,32),(220,6,3,0,7,62,151,160,420,85,1100,6,45,43,70,7,36),(220,28,4,1,58,60,301,5,180,55,380,3,72,30,86,1,24),(220,9,4,5,84,58,137,80,440,90,800,12,52,55,75,5,40),(220,33,5,4,55,55,199,7,270,80,420,8,60,45,80,4,28)]]
# Preserve the original dub and UFO/cosmic patches. Build new SURGE and CHROMA banks.
groups=[groups[0],("UFO","DEATH RAY,UFO,BLASTER,ABDUCTION,METEOR,WARP"),
 ("SURGE","SUPERNOVA,WHITEOUT,GRAVITY,THUNDER,METALLIC,IMPLOSION"),
 ("ANALOG","VELVET KEYS,SOUL BRASS,BUTTER LEAD,VINTAGE MONO,WARM POLY,DEEP SUB"),
 ("ETHEREAL","MOONLIGHT,CELESTIAL,GLASS CLOUDS,DREAMSTATE,AURORA,AFTERGLOW"),
 ("EXPERIMENTAL","BROKEN CIRCUIT,UNSTABLE ORGAN,ALIEN KEYS,METALLIC BLOOM,STRANGE ARP,GHOST SIGNAL")]
old=rows
rows=[old[0],old[1],old[6],old[8],old[9],old[10]]
names=[n for _,g in groups for n in g.split(',')]
out=['/* Generated by genpresets.py; no sample assets. */','const char *const an_families[6]={'+','.join('"'+n+'"' for n,_ in groups)+'};','const char *const an_names[AN_ENGINE_COUNT]={'+','.join('"'+n+'"' for n in names)+'};','const AnParams an_presets[AN_ENGINE_COUNT]={']
keys='pitch motion depth shape wave blend ratio attack decay sustain release noise color resonance character insert insertamt'.split()
for g,rr in enumerate(rows):
 f=[0,1,6,8,9,10][g]
 for i,row in enumerate(rr):
  d=dict(zip(keys,row))
  d.update(oneshot=int(f==6 or (f==1 and i in (0,2,4)) or (f in (3,4) and i in (4,3))),route=0 if f in (0,1,2,3,6,7) else 4 if f in (4,5,9,10) else 0,
    lfo2rate=[7,13,16,9,43,3,9,11,8,3,14][f]+i,lfo2depth=[6,22,32,21,31,25,10,30,1,8,27][f],
    lfo2shape=5 if f in (0,2,4,5,7,10) else 0,lfo2route=1 if f<8 else 4,
    time=[320,300,240,185,230,520,260,270,275,480,340][f]+i*17,feedback=[63,65,55,47,48,71,54,56,40,65,56][f],mix=[42,36,32,25,28,44,28,33,19,38,30][f],heads=2,wear=42 if f==0 else 30,wow_amt=36 if f==0 else 26,flutter_amt=22 if f==0 else 19,
    verb=[1,2,1,2,2,3,3,2,1,3,3][f],verbmix=[23,27,22,18,17,42,30,27,12,40,31][f],verbdecay=70 if f in (5,9) else 50,verbtone=55,drive=[38,25,30,40,45,22,24,32,36,15,30][f],
    filter=2 if f in (2,7) else 0,envattack=d['attack'],envdecay=max(30,d['decay']),envsustain=20,envrelease=d['release'],envamt=58 if f==6 else 18 if f in (1,3,7) else 10,
    sub=30 if f==8 and i in (0,1,3) else 8 if f>=8 else 0,glide=25 if f==8 else 8,mod1src=0,mod1dst=5,mod1amt=0,mod2src=2,mod2dst=2,mod2amt=0,arpdiv=2,arpgate=55,arpprob=100,arpratchet=1,arpoct=1,arpswing=0,arpmode=0,perf1=7,perf2=8,perf3=11,perf4=10)
  if f==0: d.update(envamt=0,filter=0)
  d.update(rise=1600,fall=1200,impact=65,texture=60,rise_sync=0,fall_sync=0,
    wave2=50,osc2oct=0,detune=7,voicing=0,voice_mode=0,drift=8,fm=0,pwm_amt=0,
    colorfx=0,coloramt=25,motionfx=0,motionamt=30,motionrate=8,motionsync=0,decayfx=0,decayamt=20,echo_type=1,fxorder=0)
  if g==2:
   d.update(oneshot=0,pitch=[90,220,65,45,180,105][i],rise=[1800,2400,1600,2200,1300,2800][i],
    fall=[1400,2400,900,2100,1200,800][i],impact=[72,45,85,95,76,86][i],texture=[70,100,25,82,48,42][i],
    shape=0,depth=5,motion=8,lfo2depth=10,route=0,noise=0,verb=3,verbmix=30,mix=16,color=72,drive=20,insert=0)
  if g>=3:
   d.update(pitch=220,oneshot=0,depth=1,lfo2depth=1,route=0,lfo2route=2,
    motion=5,shape=0,lfo2rate=3,lfo2shape=0,noise=1,glide=0,envamt=25,envsustain=20,
    wave=[50,50,75,50,50,75][i],wave2=[25,50,50,75,50,0][i],ratio=100,blend=40,detune=8,sub=15,
    voicing=[0,1,2,2,0,2][i],voice_mode=1 if g==3 and i in (2,3,5) else 0,drift=12,
    colorfx=1,coloramt=22,motionfx=1 if i in (0,1,4) else 0,motionamt=28,insert=0,drive=12,feedback=35,mix=12,verb=2,verbmix=18,
    attack=[15,35,9,4,75,5][i],decay=[400,220,180,180,650,160][i],sustain=[75,70,85,90,85,90][i],release=[260,220,160,180,540,110][i],
    color=[55,45,65,55,50,30][i],resonance=[16,23,20,28,12,25][i],envattack=15,envdecay=330,envrelease=230,pwm_amt=24 if i==1 else 0)
   if g==4:
    d.update(voice_mode=0,voicing=1 if i%2==0 else 0,wave=[25,50,0,25,50,25][i],wave2=[50,25,25,0,75,50][i],attack=[350,500,60,900,220,460][i],release=1500,
      motionfx=1,motionamt=42,verb=3,verbmix=42,mix=24,sub=6,detune=12,drift=18,envamt=15)
   if g==5:
    d.update(voice_mode=0,voicing=0,wave=[75,25,50,0,75,25][i],wave2=[50,75,0,50,25,75][i],fm=[10,0,23,39,18,8][i],
      detune=[15,12,7,17,9,24][i],drift=35,attack=[8,25,40,12,10,280][i],release=700,depth=3,lfo2depth=12,
      motionfx=[4,2,6,4,5,1][i],motionamt=33,decayfx=[5,1,4,0,3,2][i],decayamt=24,verb=3,verbmix=27)
  out.append(' {'+', '.join('.%s=%s'%x for x in d.items())+'},')
out.append('};')
Path(__file__).with_name('presets.h').write_text('\n'.join(out)+'\n')

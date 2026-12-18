const fs=require("fs"),assert=require("assert");
(async()=>{
const wasm=fs.readFileSync('anomaly-0.22.0-test.rfm1');
assert(fs.readFileSync('ANOMALY-0.22.0-test.html','utf8').includes(wasm.toString('base64')));
let {instance:{exports:e}}=await WebAssembly.instantiate(wasm,{}),v=new DataView(e.memory.buffer),p=v.getUint32(e.rfm1_get(6)+e.rfm1_layout(30),true);
e.rfm1_flash_stage(0,0);e.rfm1_init(0);let ctl=e.rfm1_alloc(76),buf=e.rfm1_alloc(512),ms=0;
function step(n){for(let i=0;i<n;i++){e.rfm1_tick(ms+=5);e.rfm1_audio(buf,128);if(i%6==0)e.rfm1_frame()}}
function press(k,n=4){let id=v.getUint8(p+e.rfm1_layout(13)+k),addr=p+e.rfm1_layout(2);v.setUint32(addr,1<<id,true);step(n);v.setUint32(addr,0,true);step(4)}
function control(k){e.rfm1_sim1_ctl(k,ctl);let s=x=>Buffer.from(e.memory.buffer,ctl+x,32).toString().split('\0')[0];return [s(12),v.getInt32(ctl,true),s(44)]}
function knobs(){return [3,4,5,6].map(control)}
function set(i,v){e.rfm1_sim1_ctl_set(i,v)}
function bounds(i){control(i);return [v.getInt32(ctl+4,true),v.getInt32(ctl+8,true)]}
function buttons(...keys){
  const mask=keys.reduce((a,k)=>a|(1<<v.getUint8(p+e.rfm1_layout(13)+k)),0);
  v.setUint32(p+e.rfm1_layout(2),mask,true);step(6)
}
function chaos(){buttons(4);buttons(4,11);buttons(4);buttons()}
function page(title){let z=knobs();console.log(title,z);return z.map(a=>a[0]).join(' ')}
function verify(i,x){set(i,x);assert.equal(control(i)[1],x,JSON.stringify(control(i))+' should be '+x)}
function sweep(i){const [lo,hi]=bounds(i),old=control(i)[1];assert(hi>lo);verify(i,lo);verify(i,hi);verify(i,old)}
step(20);const initial=knobs();assert.equal(control(0)[1],90)
press(4);const filter=page('FILTER');assert.equal(filter,'CUTOFF RESO DRIVE TYPE');assert.equal(control(6)[1],0);assert.equal(bounds(6)[1],6)
for(let mode=1;mode<=6;mode++){verify(6,mode);assert.equal(control(6)[2],['OFF','LP12','LP24','HP12','HP24','BP','NOTCH'][mode])}
for(let i=3;i<=5;i++)sweep(i)
press(4);const env=page('FILTER ENV');assert.equal(env,'ATTACK DECAY SUSTAIN RELEASE');sweep(3);
press(4);const mod=page('FILTER MOD');assert.equal(mod,'ENV AMT KEY TRK VELOCITY LFO 1');assert.notEqual(filter,mod);sweep(3);
press(4);assert.equal(page('FILTER again'),filter);verify(6,0);press(6)
chaos();const main=page('CHAOS');assert.equal(main,'AMOUNT SPEED SMOOTH RANDOM');sweep(3);chaos();const shape=page('CHAOS ENV');assert.equal(shape,env);sweep(3);
chaos();assert.equal(page('CHAOS again'),main);press(6)
const led=()=>v.getUint8(p+e.rfm1_layout(9)+7*4+1);
assert(!led());buttons(11);assert(led(),'REC LED should follow press');buttons();assert(!led(),'REC latched')
press(0);assert.equal(bounds(3)[1],3);['OFF','TUBE','FUZZ','FOLD'].forEach((name,i)=>{verify(3,i);assert.equal(control(3)[2],name)});verify(3,0);press(0);page('MOTION');
assert.equal(bounds(3)[1],4);
['OFF','CHORUS','FLANGER','VIBRATO','TREMOLO'].forEach((name,i)=>{verify(3,i);assert.equal(control(3)[2],name)})
page('TREMOLO');verify(3,0);press(6)
press(3);press(3);press(3);page('MATRIX');verify(4,17);assert.match(control(4)[2],/CUT|FREQ/);verify(4,18);assert.match(control(4)[2],/RES/);press(6)
set(1,12);set(2,2);step(30);page('TEST TONE');assert.deepEqual(bounds(3),[20,20000])
for(const hz of [20,21,1023,1024,19999,20000])verify(3,hz)
press(0);press(0);press(0);verify(3,0);press(0);verify(3,0);press(6);
verify(3,440);e.rfm1_midi_in(9|(0x90<<8)|(60<<16)|(110<<24));
step(30);assert.equal(control(3)[1],262);
for(const hz of [440,441,827,2000]){
  verify(3,hz);step(320);let last=0,z=0,peak=0;
  for(let j=0;j<345;j++){
    step(1);for(let k=0;k<128;k++){let s=v.getInt16(buf+k*4,true);peak=Math.max(peak,Math.abs(s));if(last<0&&s>=0)z++;last=s}
  }
  const f=z*44100/(345*128);console.log('Hz',hz,f,'peak',peak);assert(peak>50);assert(Math.abs(f-hz)<1.2);
}
e.rfm1_midi_in(8|(0x80<<8)|(60<<16));step(1400)
let endPeak=Math.max(...new Int16Array(e.memory.buffer,buf,256).map(x=>Math.abs(x)));assert(endPeak<100,'Stuck tone '+endPeak)
set(0,176);step(10);assert.equal(e.rfm1_flash_dirty(),0);e.rfm1_shutdown();e.rfm1_init(0);step(30);
assert.deepEqual(knobs(),initial);assert.equal(control(0)[1],90);console.log('0.10 checks OK')
})().catch(err=>{console.error(err);process.exitCode=1})

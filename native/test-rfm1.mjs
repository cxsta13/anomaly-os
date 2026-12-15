import fs from 'node:fs';
import assert from 'node:assert/strict';
const bytes=fs.readFileSync(process.argv[2]);
const wasm=new WebAssembly.Module(bytes);
assert.deepEqual(WebAssembly.Module.imports(wasm),[]);
const sections=WebAssembly.Module.customSections(wasm,'rfm1');
assert.equal(sections.length,1);const manifest=JSON.parse(new TextDecoder().decode(sections[0]));
assert.equal(manifest.abi,6);assert.equal(manifest.id,'anomaly');
const {exports:e}=new WebAssembly.Instance(wasm,{});
assert.equal(e.rfm1_version(),1);assert.equal(e.rfm1_get(5),0);
const expected=[115384,0,4,8,12,16,44,48,75,102,146,148,115348,115352,115366,115373,115380,192,0,4,8,12,16,20,24,28,32,36,92,96,100,104,108,188];
assert.deepEqual(expected.map((_,i)=>e.rfm1_layout(i)),expected);assert.equal(e.rfm1_layout(34),-1);
const dv=new DataView(e.memory.buffer), mem=new Uint8Array(e.memory.buffer);
const desc=e.rfm1_get(6),panel=dv.getUint32(desc+100,true);
const str=p=>new TextDecoder().decode(mem.subarray(p,mem.indexOf(0,p)));
assert.equal(str(dv.getUint32(desc+4,true)),manifest.id);
assert.equal(str(dv.getUint32(desc+8,true)),manifest.name);
assert.equal(str(dv.getUint32(desc+12,true)),manifest.version);
assert.equal(str(dv.getUint32(desc+16,true)),manifest.source_url);
assert.equal(str(dv.getUint32(desc+24,true)),manifest.license);
assert.equal(e.rfm1_flash_stage(0,0),1);
const path=e.rfm1_alloc(32);mem.set(Buffer.from('fm1core:staged\0'),path);e.rfm1_options(path,0,0,1);e.rfm1_boot_options(-1,0,-1);mem[panel+115380]=2;e.rfm1_init(0);e.rfm1_free(path);
assert.equal(mem[panel+115380],1);
const out=e.rfm1_alloc(128*4);
let ms=1;const white=[0,2,4,6,7,9,11,12,14,16,18,19,21,23,24,26];
const btn=n=>1<<mem[panel+115352+n];
const press=(n,hold=false)=>{dv.setUint32(panel+4,btn(n),true);e.rfm1_tick(ms++);if(hold){ms+=460;e.rfm1_tick(ms++);}dv.setUint32(panel+4,0,true);e.rfm1_tick(ms++);e.rfm1_frame();};
const enc=(i,delta)=>{dv.setInt32(panel+16+4*mem[panel+115366+i],delta,true);e.rfm1_tick(ms++);e.rfm1_frame();};
const setkeys=bits=>{dv.setUint32(panel,bits,true);e.rfm1_tick(ms++);};
const keypress=k=>{mem[panel+48+k]=110;setkeys(1<<k);setkeys(0);};
function render(blocks=80){
 let peak=0;let side=0;for(let j=0;j<blocks;j++){e.rfm1_audio(out,128);ms+=3;e.rfm1_tick(ms);if(j%20===0)e.rfm1_frame();const a=new Int16Array(e.memory.buffer,out,256);for(let n=0;n<256;n+=2){peak=Math.max(peak,Math.abs(a[n]),Math.abs(a[n+1]));side+=Math.abs(a[n]-a[n+1]);}}
 assert(peak<=24500);return [peak,side];
}
assert.equal(manifest.version,'0.4.0');
assert.equal(str(e.rfm1_label(0)),'BPM');
assert.equal(str(e.rfm1_label(1)),'ENGINE');
assert.equal(str(e.rfm1_label(2)),'PRESET');
assert.equal(str(e.rfm1_label(22)),'F');
assert.equal(str(e.rfm1_label(38)),'F#');
let side=0;
for(let b=0;b<4;b++){
 if(b)enc(1,1);
 for(let n=0;n<(b===3?18:6);n++){
  press(6,true);if(n)enc(2,1);
  mem[panel+48+7]=110;setkeys(1<<7);
  const [pk,st]=render(150);side+=st;assert(pk>100,'silent patch '+b+':'+n);
  console.log('ENGINE',b,n,pk);setkeys(0);
  if(b===2)assert(render(50)[0]>100,'SURGE release silent');
 }
}
assert(side>0,'stereo side absent');
press(6,true);enc(1,-3); // DUB
for(let k=0;k<27;k++){press(6,true);mem[panel+48+k]=110;setkeys(1<<k);assert(render(10)[0]>100,'silent key '+k);setkeys(0);}
enc(1,3); // CHROMA
press(6,true);setkeys((1<<7)|(1<<11)|(1<<14));assert(render(100)[0]>100,'poly silent');setkeys(0);
press(6,true);press(8);assert.equal(str(e.rfm1_label(3)),'PATTERN');setkeys((1<<7)|(1<<11)|(1<<14));assert(render(260)[0]>100,'ARP silent');setkeys(0);press(8);press(6,true);assert.equal(render(2)[0],0);
press(2);assert.equal(str(e.rfm1_label(3)),'ATTACK');press(2,true);assert.equal(str(e.rfm1_label(3)),'ATTACK');
press(3);assert.equal(str(e.rfm1_label(3)),'SHAPE');press(3,true);assert.equal(str(e.rfm1_label(3)),'SOURCE');
press(4);assert.equal(str(e.rfm1_label(3)),'WAVE 1');press(4);assert.equal(str(e.rfm1_label(3)),'WAVE 2');press(4);assert.equal(str(e.rfm1_label(3)),'MODEL');
press(4,true);assert.equal(str(e.rfm1_label(3)),'TYPE');press(0);assert.equal(str(e.rfm1_label(3)),'TYPE');press(0);assert.equal(str(e.rfm1_label(3)),'TYPE');press(0);assert.equal(str(e.rfm1_label(3)),'TIME');press(0);assert.equal(str(e.rfm1_label(3)),'HEADS');press(0);assert.equal(str(e.rfm1_label(3)),'TYPE');press(0,true);assert.equal(str(e.rfm1_label(3)),'ORDER');
const before=e.rfm1_flash_dirty();press(7);assert.equal(e.rfm1_flash_dirty(),before+1);enc(0,5);assert.equal(dv.getInt32(panel+16,true),0);
press(11);assert.equal(str(e.rfm1_label(3)),'ORDER','REC must do nothing');
const lcd=new Uint8Array(e.memory.buffer,panel+148,115200);assert(new Set(lcd).size>4,'LCD empty');
const bmp=Buffer.alloc(15+240*240*3);const header=Buffer.from('P6\n240 240\n255\n');for(let i=0;i<57600;i++){const v=(lcd[2*i]<<8)|lcd[2*i+1];bmp[15+i*3]=((v>>11)&31)*255/31;bmp[16+i*3]=((v>>5)&63)*255/63;bmp[17+i*3]=(v&31)*255/31;}
fs.writeFileSync('build/rfm1/screen.ppm',Buffer.concat([header,bmp.subarray(15)]));
press(6,true);assert.equal(render(3)[0],0,'panic not silent');e.rfm1_free(out);
const x=e.rfm1_alloc(1048576);assert(x>0);e.rfm1_free(x);assert(e.rfm1_alloc(1048576)>0);
console.log('ABI6, boot, 36 timbres, all 27 keys, SURGE release, banks, synth, stereo, ARP, pages, persistence, encoder, screen, panic and allocation PASS.');

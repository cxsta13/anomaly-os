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
let ms=0;const keys=[0,2,4,6,7,9];
const btn = n => 1<<mem[panel+115352+n];
const press = n => {dv.setUint32(panel+4,btn(n),true);e.rfm1_tick(ms++);dv.setUint32(panel+4,0,true);e.rfm1_tick(ms++);e.rfm1_frame();};
assert.equal(str(e.rfm1_label(22)),'CLASSIC');
for (let i=0;i<12;i++){
 if(i===6){press(1);assert.equal(str(e.rfm1_label(22)),'RAY');}
 const k=keys[i%6];mem[panel+48+k]=110;dv.setUint32(panel,1<<k,true);e.rfm1_tick(ms++);let pk=0;
 for(let j=0;j<120;j++){e.rfm1_tick(ms++);e.rfm1_audio(out,128);if(j%5===0)e.rfm1_frame();const a=new Int16Array(e.memory.buffer,out,256);for(let n=0;n<256;n+=2){assert.equal(a[n],a[n+1]);pk=Math.max(pk,Math.abs(a[n]));}}
 assert(pk>100,'silent mode '+i);assert(pk<=24500);console.log('FX',i+1,'PCM peak',pk);
 dv.setUint32(panel,0,true);e.rfm1_tick(ms++);e.rfm1_audio(out,128);
}
press(2);assert.equal(str(e.rfm1_label(3)),'ATTACK');
press(3);assert.equal(str(e.rfm1_label(3)),'SHAPE');
press(3);assert.equal(str(e.rfm1_label(6)),'DEPTH');
press(0);assert.equal(str(e.rfm1_label(3)),'TIME');press(0);assert.equal(str(e.rfm1_label(3)),'HEADS');press(0);assert.equal(str(e.rfm1_label(3)),'TYPE');
const before=e.rfm1_flash_dirty();press(7);assert.equal(e.rfm1_flash_dirty(),before+1);
dv.setInt32(panel+16+2*4,5,true);e.rfm1_tick(ms++);e.rfm1_frame();
assert.equal(dv.getInt32(panel+16+2*4,true),0);
const lcd=new Uint8Array(e.memory.buffer,panel+148,115200);assert(new Set(lcd).size>4,'LCD empty');
const bmp=Buffer.alloc(15+240*240*3);const header=Buffer.from('P6\n240 240\n255\n');for(let i=0;i<57600;i++){const v=(lcd[2*i]<<8)|lcd[2*i+1];bmp[15+i*3]=((v>>11)&31)*255/31;bmp[16+i*3]=((v>>5)&63)*255/63;bmp[17+i*3]=(v&31)*255/31;}
fs.writeFileSync('build/rfm1/screen.ppm',Buffer.concat([header,bmp.subarray(15)]));
const home=mem[panel+115352+6];dv.setUint32(panel+4,1<<home,true);e.rfm1_tick(ms++);e.rfm1_audio(out,128);assert(new Int16Array(e.memory.buffer,out,256).every(x=>x===0),'panic not silent');e.rfm1_free(out);
const x=e.rfm1_alloc(1048576);assert(x>0);e.rfm1_free(x);assert(e.rfm1_alloc(1048576)>0);
console.log('ABI6, boot, 12 engines, pages, persistence, encoder, screen, panic and allocation PASS.');

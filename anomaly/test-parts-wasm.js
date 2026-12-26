const fs=require('fs'),assert=require('assert');
(async()=>{
 const {instance:{exports:e}}=await WebAssembly.instantiate(fs.readFileSync(process.argv[2]),{});const v=new DataView(e.memory.buffer),p=v.getUint32(e.rfm1_get(6)+e.rfm1_layout(30),true);
 e.rfm1_flash_stage(0,0);e.rfm1_init(0);let ctl=e.rfm1_alloc(76),buf=e.rfm1_alloc(512),ms=0;
 const addr=p+e.rfm1_layout(2),id=k=>v.getUint8(p+e.rfm1_layout(13)+k);
 function step(n=8){let peak=0;for(let i=0;i<n;i++){e.rfm1_tick(ms+=5);e.rfm1_audio(buf,128);if(i%6===0)e.rfm1_frame();for(let k=0;k<256;k++)peak=Math.max(peak,Math.abs(v.getInt16(buf+2*k,true)))}return peak}
 function buttons(...keys){v.setUint32(addr,keys.reduce((a,k)=>a|(1<<id(k)),0),true);step(6)}
 function press(k,n=4){v.setUint32(addr,1<<id(k),true);step(n);buttons()}
 function read(i){e.rfm1_sim1_ctl(i,ctl);return [v.getInt32(ctl,true),Buffer.from(e.memory.buffer,ctl+12,32).toString().split('\0')[0],Buffer.from(e.memory.buffer,ctl+44,32).toString().split('\0')[0]]}
 function set(i,val){e.rfm1_sim1_ctl_set(i,val);step(4)}
 function focus(){buttons(4);buttons(4,7);buttons(4);buttons()}
 function note(n,on){e.rfm1_midi_in((on?9:8)|((on?0x90:0x80)<<8)|(n<<16)|((on?100:0)<<24));step(8)}
 step(20);set(1,7);step(40);press(7,115);assert.equal(read(3)[1],'MODE');set(3,1);assert.equal(read(3)[2],'LAYER');assert.equal(read(6)[2],'DOCTOR');
 press(6);const a=read(4)[0];note(60,true);note(64,true);assert(step(30)>100);focus();assert.equal(read(1)[2],'DOCTOR');set(4,20);assert(step(30)>100);focus();assert.equal(read(4)[0],a);
 press(7,115);set(0,1);assert.equal(read(3)[1],'LEVEL A');
 set(3,0);set(4,100);assert(step(100)>100,'B alone silent');
 set(3,100);set(4,0);assert(step(100)>100,'A alone silent');
 set(4,100);note(60,false);note(64,false);press(6);press(7,115);set(3,2);assert.equal(read(3)[2],'CH+LEAD');
 press(6);press(8,115);assert.equal(read(3)[1],'MODE');set(6,1);
 for(const n of [48,52,55,59]){note(n,true);note(n,false)}press(7);press(6);
 note(53,true);note(72,true);assert(step(40)>100);focus();assert.equal(read(1)[2],'DOCTOR');assert(step(50)>100);note(72,false);note(53,false);
 console.log('WASM PARTS: physical button long press, A/B focus, live editing, A/B isolated sound, chord learn, lead sound PASS');
})().catch(e=>{console.error(e);process.exit(1)});

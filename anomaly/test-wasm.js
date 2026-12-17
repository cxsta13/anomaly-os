const fs=require('fs'),assert=require('assert');
(async()=>{
 const code=fs.readFileSync(process.argv[2]), {instance}=await WebAssembly.instantiate(code,{}),e=instance.exports;
 const v=new DataView(e.memory.buffer),m=new Uint8Array(e.memory.buffer);
 const panel=v.getUint32(e.rfm1_get(6)+e.rfm1_layout(30),true);
 assert(panel>0);e.rfm1_flash_stage(0,0);e.rfm1_init(0);
 const ctl=e.rfm1_alloc(76),buf=e.rfm1_alloc(512);let total=0;
 const names=["REEL","ORBIT","ATOM","PHANTOM","PLASMA","MUTANT","SPRING","MELTDOWN","PARADOX","VENOM","ORACLE","CHROME","DUB SIREN","DOCTOR","ANOMALY","MAMMOTH"];
 function text(p){let end=p;while(m[end])end++;return Buffer.from(m.slice(p,end)).toString()}
 for(let i=0;i<16;i++){
  e.rfm1_sim1_ctl_set(1,i);e.rfm1_sim1_ctl(1,ctl);assert.equal(text(ctl+44),names[i]);
  e.rfm1_sim1_ctl(2,ctl);let n=v.getInt32(ctl+8,true)+1;
  assert.equal(n,i===12?4:(i===7||i===13)?9:8);
  for(let a=0;a<n;a++){
   e.rfm1_sim1_ctl_set(2,a);
   e.rfm1_midi_in(9|(0x90<<8)|(60<<16)|(127<<24));
   let peak=0;for(let j=0;j<80;j++){e.rfm1_audio(buf,128);for(let k=0;k<256;k++)peak=Math.max(peak,Math.abs(v.getInt16(buf+k*2,true)));}
   e.rfm1_midi_in(8|(0x80<<8)|(60<<16));for(let j=0;j<80;j++)e.rfm1_audio(buf,128);
   assert(peak>20,names[i]+" silent "+a);total++;
  }
  e.rfm1_tick(i*6000+1000);e.rfm1_frame();
  console.log(names[i],n,"presets passed");
 }
 console.log("TOTAL",total,"patches");
})().catch(e=>{console.error(e);process.exit(1)});

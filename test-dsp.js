import assert from 'node:assert/strict';
import {AnomalyDSP,FX} from './dsp.js';
for(const sr of [44100,48000]){
  for(let i=0;i<FX.length;i++){
    const dsp=new AnomalyDSP(sr);dsp.set(FX[i]);dsp.trigger(i);const output=new Float32Array(sr*2);dsp.render(output);
    const rms=Math.sqrt(output.reduce((a,v)=>a+v*v,0)/output.length);
    assert(output.every(Number.isFinite));assert(rms>.001 && rms<.5,`engine ${i}: ${rms}`);assert(output.every(v=>Math.abs(v)<=.74));dsp.release();dsp.render(new Float32Array(sr));dsp.panic();let silence=dsp.render(new Float32Array(1024));assert(silence.every(v=>v===0));console.log(`${sr}Hz ${FX[i].name}: RMS ${rms.toFixed(3)} PASS`);
  }
  const dsp=new AnomalyDSP(sr);dsp.set({pitch:48,motion:30,depth:100,color:100,feedback:108,character:100,mix:100,volume:100,chaos:true,throw:true});dsp.trigger(3);for(let j=0;j<8;j++){dsp.set({time:j%2?35:1400});assert(dsp.render(new Float32Array(sr)).every(v=>Number.isFinite(v)&&Math.abs(v)<.74));}console.log(`${sr}Hz maximum feedback / time sweep PASS`);
}

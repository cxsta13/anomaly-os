import {AnomalyDSP} from './dsp.js';
class AnomalyProcessor extends AudioWorkletProcessor {
  constructor(){super();this.dsp=new AnomalyDSP(sampleRate);this.frames=0;this.port.onmessage=({data:m})=>{if(m.type==='set')this.dsp.set(m.values);if(m.type==='trigger')this.dsp.trigger(m.engine);if(m.type==='release')this.dsp.release();if(m.type==='panic')this.dsp.panic();};}
  process(_inputs,outputs){const channel=outputs[0]?.[0];if(channel){this.dsp.render(channel);this.frames+=channel.length;if(this.frames>=sampleRate/24){this.frames=0;this.port.postMessage({level:this.dsp.level,active:this.dsp.active});}}return true;}
}
registerProcessor('anomaly-processor',AnomalyProcessor);

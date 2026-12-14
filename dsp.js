// ANOMALY OS • original procedural sound effects. No samples or dependencies.
// Audio engine deliberately separates the real-time DSP from the browser UI.
export const FX = [
  {name:'DUB SIREN', key:'1', pitch:0, motion:4.2, depth:64, color:48, character:42, time:340, feedback:72, mix:42, hold:true},
  {name:'DEATH RAY', key:'2', pitch:12, motion:3.4, depth:88, color:66, character:57, time:210, feedback:66, mix:45, hold:false},
  {name:'UFO SIGNAL', key:'3', pitch:-12, motion:6.4, depth:78, color:42, character:48, time:380, feedback:82, mix:46, hold:true},
  {name:'RADIO STATIC', key:'4', pitch:0, motion:9, depth:75, color:59, character:65, time:190, feedback:59, mix:36, hold:true},
  {name:'COSMIC DROP', key:'5', pitch:7, motion:2.1, depth:74, color:52, character:34, time:290, feedback:75, mix:47, hold:false},
  {name:'BLACK HOLE', key:'6', pitch:-24, motion:.6, depth:56, color:33, character:76, time:640, feedback:90, mix:58, hold:true}
];
const TAU=2*Math.PI, clamp=(v,a,b)=>Math.min(b,Math.max(a,v)), sat=x=>x/(1+Math.abs(x)), lerp=(a,b,t)=>a+(b-a)*t;
const blep=(p,d)=>p<d ? 2*(p/d)-(p/d)**2-1 : p>1-d ? ((p-1)/d)**2+2*(p-1)/d+1 : 0;
function pulse(p,d,w){return (p<w?1:-1)+blep(p,d)-blep((p+1-w)%1,d)}
function saw(p,d){return 2*p-1-blep(p,d)}
export class AnomalyDSP {
  constructor(sr=48000){
    this.sr=sr; this.buf=new Float32Array(Math.ceil(sr*1.6)+8); this.pos=0;
    this.params={...FX[0],volume:58,tape:true,chaos:false,throw:false}; this.p={...this.params};
    this.engine=0; this.gate=false; this.active=false; this.env=0; this.age=0; this.phase=0; this.phase2=0; this.lfo=0; this.wow=0; this.flutter=0; this.sampleHold=0; this.rng=0x132b7ad5; this.delaySamples=sr*.34; this.lp=0;this.hp=0;this.tapeLP=0;this.tapeDC=0;this.z1=0;this.z2=0;this.counter=0;this.coeff=[1,0,0,0,0];this.level=0;this.drift=0;
  }
  set(values){for (const [key,val] of Object.entries(values)) { if (!(key in this.params)) continue; if (typeof this.params[key]==='boolean') this.params[key]=Boolean(val); else if (typeof this.params[key]==='number'&&Number.isFinite(val)) this.params[key]=val; }}
  trigger(engine){this.engine=clamp(engine|0,0,FX.length-1);this.gate=true;this.active=true;this.age=0;this.env=0;this.phase=0;this.phase2=0;this.lfo=0;this.sampleHold=this.noise();}
  release(){this.gate=false;}
  panic(){this.gate=false;this.active=false;this.env=0;this.buf.fill(0);this.z1=this.z2=this.tapeLP=this.tapeDC=this.lp=this.hp=0;this.level=0;}
  noise(){let x=this.rng; x^=x<<13;x^=x>>>17;x^=x<<5;this.rng=x;return (x>>>0)/2147483648-1;}
  render(out){
    const sr=this.sr,p=this.p,t=this.params,buf=this.buf,N=buf.length,dt=1/sr;
    const smooth=1-Math.exp(-1/(sr*.012)), envA=1-Math.exp(-1/(sr*.006)),envR=1-Math.exp(-1/(sr*.065));
    for(let i=0;i<out.length;i++){
      for(const k of ['pitch','motion','depth','color','character','time','feedback','mix','volume'])p[k]+=(t[k]-p[k])*smooth;
      const depth=clamp(p.depth/100,0,1),ch=clamp(p.character/100,0,1),col=clamp(p.color/100,0,1),chaos=t.chaos?1:0;
      let input=0;
      this.wow=(this.wow+.57*dt)%1;this.flutter=(this.flutter+9.7*dt)%1;
      const drift=Math.sin(TAU*this.wow)*.32+Math.sin(TAU*this.flutter)*.045+chaos*this.sampleHold*2.5;
      if(this.active){
        this.age+=dt;const a=this.age;let oldLfo=this.lfo;this.lfo=(this.lfo+clamp(p.motion,.08,30)*dt*(1+chaos*.6))%1;if(this.lfo<oldLfo)this.sampleHold=this.noise();
        const l=Math.sin(TAU*this.lfo), tri=1-4*Math.abs(this.lfo-.5), step=this.lfo<.5?1:-1, n=this.noise();
        let f=220*2**((clamp(p.pitch,-48,48)+drift)/12),amp=1,band=false,raw=0,ratio=1;
        switch(this.engine){
          case 0: f*=2**((lerp(step,tri,ch)*depth*15)/12);ratio=2;break;
          case 1: f*=2**((18-depth*55*(1-Math.exp(-a*(2+p.motion*1.5))))/12);amp=Math.exp(-a*(2.8+p.motion*.65));ratio=2.8;break;
          case 2: f*=2**((l*depth*16+this.sampleHold*chaos*5)/12);ratio=lerp(1.006,1.065,ch);break;
          case 3: f*=2**((this.sampleHold*depth*28)/12);ratio=3.2;band=true;break;
          case 4: f*=2**((29-depth*52*(1-Math.exp(-a*(12+p.motion*4))))/12);amp=Math.exp(-a*(5+p.motion*1.5));ratio=1.5;break;
          case 5: f*=.55*2**((l*depth*7)/12);ratio=lerp(1.5,2.73,ch);break;
        }
        f=clamp(f,14,sr*.19);const d=f*dt,d2=clamp(f*ratio*dt,0,.28);this.phase=(this.phase+d)%1;this.phase2=(this.phase2+d2)%1;const s=Math.sin(TAU*this.phase),s2=Math.sin(TAU*this.phase2),pu=pulse(this.phase,d,.5+.24*ch*l),sw=saw(this.phase,d);
        switch(this.engine){
          case 0:raw=lerp(pu,s,ch*.48)*(.8+.2*l);break;
          case 1:raw=lerp(s,sw,ch)*.75+Math.sin(TAU*this.phase+ch*3*s2)*.25;break;
          case 2:raw=lerp(s*.55+s2*.45,Math.sin(TAU*this.phase+ch*3.7*s2),ch*.8);raw*=.73+.27*l;break;
          case 3:raw=n*(.6+.4*l)*(.7+.3*this.sampleHold)+s*.24*(1-ch)+pu*.12*ch;break;
          case 4:raw=Math.sin(TAU*this.phase+ch*2.3*s2)*.87+n*.13*ch;break;
          case 5:raw=lerp(s*.67+s2*.33,s*s2*.75+sw*.25,ch)*(.75+.25*l)+n*.09*ch;break;
        }
        const oneShot=!FX[this.engine].hold;const target=oneShot?(amp>.0005?1:0):(this.gate?1:0);this.env+=(target-this.env)*(target>this.env?envA:envR);
        if(target===0&&this.env<.0008){this.env=0;this.active=false;}
        // Resonant low pass or band pass, recalculated at control rate.
        if((this.counter++&31)===0){const cutoff=clamp((band? f*2.1:180*2**(col*5.7))*(1+depth*.25*l),90,sr*.42);const q=band?lerp(2,10,ch):lerp(.65,3.8,ch);const w=TAU*cutoff/sr,c=Math.cos(w),alpha=Math.sin(w)/(2*q),norm=1/(1+alpha);this.coeff=band?[alpha*norm,0,-alpha*norm,-2*c*norm,(1-alpha)*norm]:[(1-c)*.5*norm,(1-c)*norm,(1-c)*.5*norm,-2*c*norm,(1-alpha)*norm];}
        const [b0,b1,b2,a1,a2]=this.coeff;const y=b0*raw+this.z1;this.z1=b1*raw-a1*y+this.z2;this.z2=b2*raw-a2*y;
        input=sat(y*(1+ch*3.5+chaos*1.8))*this.env*amp*.72;
      }
      // A moving fractional read head creates real varispeed pitch bends.
      const desired=clamp(p.time,35,1400)*sr/1000;this.delaySamples+=(desired-this.delaySamples)*(1-Math.exp(-1/(sr*.09)));
      const mod=sr*(.0015*Math.sin(TAU*this.wow)+.00027*Math.sin(TAU*this.flutter))*(.5+ch+chaos);
      let r=this.pos-clamp(this.delaySamples+mod,2,N-3);if(r<0)r+=N;const j=Math.floor(r),wet=lerp(buf[j],buf[(j+1)%N],r-j);
      this.tapeLP+=(wet-this.tapeLP)*(.12+.24*(1-ch));this.tapeDC+=(this.tapeLP-this.tapeDC)*.003;
      const fb=t.tape?clamp(p.feedback/100+(t.throw?.17:0),0,1.08):0;
      buf[this.pos]=sat((t.tape?input*(t.throw?1.35:.83):0)+(this.tapeLP-this.tapeDC)*fb*1.2)*.9;this.pos=(this.pos+1)%N;
      const mix=t.tape?clamp(p.mix/100+(t.throw?.22:0),0,.95):0;
      let value=sat((input*(1-mix*.42)+wet*mix*1.3)*1.5)*clamp(p.volume/100,0,1)*.73;
      if(!Number.isFinite(value)){this.panic();value=0;}
      out[i]=value;this.level=Math.max(Math.abs(value),this.level*.9995);
    }
    return out;
  }
}

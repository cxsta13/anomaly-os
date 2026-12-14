/* This test drives the unmodified upstream wasm3 v0.5.0 interpreter as a host.
 * The testing library is compiled separately from the firmware and never included in the RFM1 module.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "wasm3.h"
static IM3Runtime runtime;
static void check(M3Result r,const char*s){
 if(r){fprintf(stderr,"%s failed: %s\n",s,r);exit(1);}
}
static void require(int ok,const char*s){if(!ok){fprintf(stderr,"FAIL: %s\n",s);exit(1);}}
static IM3Function find(const char*s){IM3Function f;check(m3_FindFunction(&f,runtime,s),s);return f;}
static uint32_t ret0(const char*s){IM3Function f=find(s);check(m3_CallV(f),s);uint32_t v;check(m3_GetResultsV(f,&v),s);return v;}
static uint32_t ret1(const char*s,uint32_t a){IM3Function f=find(s);check(m3_CallV(f,a),s);uint32_t v;check(m3_GetResultsV(f,&v),s);return v;}
static uint32_t ret2(const char*s,uint32_t a,uint32_t b){IM3Function f=find(s);check(m3_CallV(f,a,b),s);uint32_t v;check(m3_GetResultsV(f,&v),s);return v;}
static void call0(const char*s){check(m3_CallV(find(s)),s);}
static void call1(const char*s,uint32_t a){check(m3_CallV(find(s),a),s);}
static void call2(const char*s,uint32_t a,uint32_t b){check(m3_CallV(find(s),a,b),s);}
static uint32_t rd32(const uint8_t*p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static void wr32(uint8_t*p,uint32_t v){for(int i=0;i<4;i++)p[i]=(uint8_t)(v>>(i*8));}
static int16_t rd16(const uint8_t*p){return (int16_t)((uint16_t)p[0]|((uint16_t)p[1]<<8));}
int main(int argc,char**argv){
 require(argc==2,"file arg");FILE*f=fopen(argv[1],"rb");require(f!=0,"open");fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);uint8_t*binary=malloc((size_t)n);require(binary!=0,"malloc");require(fread(binary,1,(size_t)n,f)==(size_t)n,"read");fclose(f);
 IM3Environment env=m3_NewEnvironment();require(env!=0,"env");runtime=m3_NewRuntime(env,256*1024,0);require(runtime!=0,"runtime");IM3Module mod;
 check(m3_ParseModule(env,&mod,binary,(uint32_t)n),"parse");
 check(m3_LoadModule(runtime,mod),"load");
 check(m3_CompileModule(mod),"compile all functions");
 puts("wasm3 0.5.0 parsed, loaded and compiled ALL functions");
 require(ret0("rfm1_version")==1,"format version");
 require(ret1("rfm1_layout",0)==115384,"panel size");
 require(ret1("rfm1_layout",17)==192,"descriptor size");
 uint32_t desc=ret1("rfm1_get",6);uint32_t size;uint8_t*mem=m3_GetMemory(runtime,&size,0);require(desc>0&&desc+192<size,"descriptor");
 uint32_t p=rd32(mem+desc+100);require(p+115384<size,"panel");
 require(ret2("rfm1_flash_stage",0,0)==1,"stage");
 uint32_t path=ret1("rfm1_alloc",32);require(path>0,"alloc path");strcpy((char*)mem+path,"fm1core:staged");check(m3_CallV(find("rfm1_options"),path,0,0,1),"options");
 IM3Function boot=find("rfm1_boot_options");check(m3_CallV(boot,-1,0,-1),"boot options");uint32_t br;check(m3_GetResultsV(boot,&br),"boot result");require(br==1,"boot opts accepted");
 mem[p+115380]=2;call1("rfm1_init",0);call1("rfm1_free",path);require(mem[p+115380]==1,"panel ready");
 uint32_t out=ret1("rfm1_alloc",512);require(out>0,"audio alloc");uint32_t ms=0;uint8_t keys[6]={0,2,4,6,7,9};
 uint32_t home=1u<<mem[p+115352+6];
 IM3Function tick=find("rfm1_tick"),audio=find("rfm1_audio"),frame=find("rfm1_frame");
 for(int i=0;i<12;i++){
   if(i==6){wr32(mem+p+4,1u<<mem[p+115352+1]);check(m3_CallV(tick,ms++),"bank toggle");wr32(mem+p+4,0);check(m3_CallV(tick,ms++),"bank release");}
   wr32(mem+p+4,home);check(m3_CallV(tick,ms++),"panic tick");wr32(mem+p+4,0);check(m3_CallV(tick,ms++),"release panic");
   wr32(mem+p,1u<<keys[i%6]);mem[p+48+keys[i%6]]=110;check(m3_CallV(tick,ms++),"key down");int peak=0;
   for(int j=0;j<32;j++){check(m3_CallV(tick,ms++),"tick");check(m3_CallV(audio,out,128),"audio");if(j%8==0)check(m3_CallV(frame),"frame");
     for(int k=0;k<128;k++){int x=rd16(mem+out+k*4),y=rd16(mem+out+k*4+2);require(x==y,"mono stereo duplicate");if(abs(x)>peak)peak=abs(x);}}
   printf("wasm3 FX %d: PCM peak %d\n",i+1,peak);require(peak>100&&peak<=24500,"audio bounded and non-silent");
   wr32(mem+p,0);check(m3_CallV(tick,ms++),"key up");
 }
 wr32(mem+p+16+2*4,5);check(m3_CallV(tick,ms++),"encoder");check(m3_CallV(frame),"screen");require(rd32(mem+p+16+2*4)==0,"encoder consumed");require(rd32(mem+p+115348)>0,"screen written");
 wr32(mem+p+4,home);check(m3_CallV(tick,ms++),"panic");check(m3_CallV(audio,out,128),"panic audio");for(int i=0;i<256;i++)require(rd16(mem+out+2*i)==0,"panic silence");
 call1("rfm1_free",out);call0("rfm1_shutdown");
 puts("wasm3: boot, 12 engines, framebuffer, encoder, panic PASS");m3_FreeRuntime(runtime);m3_FreeEnvironment(env);free(binary);return 0;
}

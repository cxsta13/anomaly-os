#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "wasm3.h"
static void ck(M3Result r){if(r){fprintf(stderr,"%s\n",r);exit(1);}}
int main(int argc,char **argv){
 FILE *f=fopen(argv[1],"rb");if(!f)return 1;fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);
 uint8_t *bytes=malloc(n);if(!bytes||fread(bytes,1,n,f)!=(size_t)n)return 2;fclose(f);
 IM3Environment e=m3_NewEnvironment();IM3Runtime r=m3_NewRuntime(e,256*1024,0);IM3Module m;IM3Function fn;
 ck(m3_ParseModule(e,&m,bytes,n));ck(m3_LoadModule(r,m));ck(m3_CompileModule(m));
 ck(m3_FindFunction(&fn,r,"rfm1_init"));ck(m3_CallV(fn,0));
 ck(m3_FindFunction(&fn,r,"rfm1_tick"));ck(m3_CallV(fn,50));
 ck(m3_FindFunction(&fn,r,"rfm1_frame"));ck(m3_CallV(fn));
 puts("wasm3 0.5: compile, init, tick, frame PASS");
 m3_FreeRuntime(r);m3_FreeEnvironment(e);free(bytes);return 0;
}

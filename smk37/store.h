// SPDX-License-Identifier: GPL-3.0-only
// One group per sector. Commit by writing header last, leaving current copy intact.
#define GROUPS 9
#define SZ 4096
typedef struct {
    uint32_t magic,version,group,seq,used,check,res[2];
    uint8_t data[SZ-32];
} Sector;
static Sector buf __attribute__((aligned(4)));
static uint32_t current[GROUPS],seqno[GROUPS],freebits,older[GROUPS];
static int scanned,loaded=-1;
static uint32_t digest(void){
    uint32_t h=2166136261u;
    for(unsigned i=0;i<SZ;i++)if(i<20||i>=24)h=(h^((uint8_t*)&buf)[i])*16777619u;
    return h;
}
static int valid(void){
    return buf.magic==0x314e5341u&&buf.version==1&&buf.group<GROUPS&&buf.seq&&buf.check==digest();
}
static int scan37(void){
    if(!flash_ok)return 0;
    if(scanned)return 1;
    freebits=0;loaded=-1;
    for(int j=0;j<GROUPS;j++)current[j]=older[j]=seqno[j]=0;
    for(unsigned a=FL_DATA_LO,i=0;a<FL_DATA_HI;a+=SZ,i++){
        if(a==0xaf000u)continue; // platform family marker
        if(st_read(a,&buf,SZ))return 0;
        if(valid()){
            unsigned g=buf.group;
            if(buf.seq>seqno[g]){
                older[g]=current[g];current[g]=a;seqno[g]=buf.seq;
            }else older[g]=a;
        }else{
            int k=0;while(k<SZ&&((uint8_t*)&buf)[k]==255)k++;
            if(k==SZ)freebits|=1u<<i;
        }
    }
    return scanned=1;
}
static int fetch37(unsigned g){
    if(g>=GROUPS||!scan37())return 0;
    if(loaded==(int)g)return 1;
    loaded=-1;
    if(current[g]){
        if(st_read(current[g],&buf,SZ)||!valid()||buf.group!=g||buf.seq!=seqno[g])return 0;
    }else{
        for(unsigned i=0;i<SZ;i++)((uint8_t*)&buf)[i]=0;
        buf.group=g;buf.magic=0x314e5341u;buf.version=1;
    }
    loaded=g;return 1;
}
// 5 groups of 24 sounds, 3 groups of 6 scenes.
int store37(int id,void *record,unsigned size,int write){
    if(id<0||id>=154)return -1;
    unsigned g=id>=138?8:id<120?id/24:5+(id-120)/6;
    unsigned width=(id>=138||id<120)?160:640,k=id>=138?id-138:id<120?id%24:(id-120)%6;
    if(size>width||!fetch37(g))return -1;
    uint8_t *p=buf.data+k*width,*r=record;
    if(!write){
        if(!(buf.used&(1u<<k)))return 0;
        for(unsigned j=0;j<size;j++)r[j]=p[j];
        return 1;
    }
    unsigned a=older[g];
    if(!a)for(unsigned i=0;i<30;i++)if(freebits&(1u<<i)){a=FL_DATA_LO+i*SZ;break;}
    if(!a||a==current[g]||a<FL_DATA_LO||a+SZ>FL_DATA_HI||a==0xaf000u||a%SZ)return -2;
    if(older[g]&&erase37(a))goto fail;
    for(unsigned j=0;j<size;j++)p[j]=r[j];
    buf.used|=1u<<k;buf.seq++;buf.check=digest();
    unsigned expected=buf.check;
    if(fl_write(a+32,buf.data,sizeof buf.data)||fl_write(a,(uint8_t*)&buf,32)||
       st_read(a,&buf,SZ)||!valid()||buf.check!=expected)goto fail;
    freebits&=~(1u<<((a-FL_DATA_LO)/SZ));
    older[g]=current[g];current[g]=a;seqno[g]=buf.seq;
    return 1;
fail:
    scanned=0;loaded=-1;return -1;
}

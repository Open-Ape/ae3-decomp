#include "game/entity/boss_bossBase.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: VU constant vector in vf0 */
register v4sf vz asm("vf0");

/* matching device: EE ppacw for paired lanes */
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline v4sf normalize(v4si a)
{
    v4sf v=(v4sf)a;
    v4sf d=__builtin_mips5900_vmul(15,v,v,v);
    d=__builtin_mips5900_vaddbc(11,d,d,2,d);
    d=__builtin_mips5900_vaddbc(15,d,d,4,d);
    float inv=__builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz,8,d,1));
    return __builtin_mips5900_vmulf(15,v,inv,v);
}
struct Name { u128 a,b; };
extern "C" {
Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(void *,const Name &,v4si,int);
void func_0010D530(void *);
void func_0010D3DC(void *);
s32 func_00103E60(void *,void *,void *);
}
#define AT(type,off) (*(type *)(self+(off)))
#define BASE ((boss_bossBase *)self)
extern "C" {
void func_0010D13C(void *,void *,void *,int,int);
void func_0010D1AC(void *,void *);
void func_0010D6D4(void *,void *,void *,int);
void func_0010CD14(void *);
void func_0010E4CC(void *,void *,const Name &,void *,int);
void func_0010EFE0(u8 *, const char *);
void func_00108990(void *, float);
void func_001043E8(void *, int,int);
void func_004432CC(void *);
void func_00443490(void *);
int func_001057F4();
int func_00276780(void *,const Name &);
float func_0036F4D4(void *);
int func_00271764();
int func_003713F8(int,const Name &);
void func_00105FD4(v4si);
void *entities_find_0020B130(const Name &);
extern char D_00631078[];
extern char D_00631098[];
extern u8 D_006354E0[];
extern u8 D_006354EA[];
extern char D_00698E48[];
extern char D_006A31C0[];
extern char boss_StartDemoSP2_vtable[];
extern char D_006BF9B0[];
extern char D_006BF9C8[];
extern char D_006BFE10[];
extern char D_006C0100[];
extern char D_006C01E8[];
extern char D_006C01F8[];
extern char D_006C0210[];
extern char D_006C0228[];
extern char D_006C0240[];
extern char D_006C0250[];
extern char D_006C0260[];
extern char D_006C0280[];
extern char D_006C0298[];
extern char D_006C02A0[];
extern char D_006C02B0[];
extern char D_006C02C0[];
extern char D_006C02D0[];
extern char D_006C02D8[];
extern char D_006C02E8[];
extern char D_006C02F8[];
}
extern "C" void boss_StartDemoSP2_construct(u8 *self)
{
    boss_bossBase_construct_base(self,Octaword_fromText(D_006C01E8),Vec4(0,0,0,0),6);
    AT(void *,0)=boss_StartDemoSP2_vtable;
    /* matching device: empty member construction loop */
    int n=1;
    do { --n; } while (n!=-1);
    u8 *part=self+0x180;
    for(int i=1;i!=-1;--i,part+=0xE0) func_0010D3DC(part);
    func_0010D3DC(self+0x340);
    func_0010D530(self+0x420);
    func_0010D530(self+0x4A0);
    func_0010D530(self+0x520);
    func_0010D530(self+0x5A0);
    func_0010D530(self+0x620);
    func_0010D530(self+0x6A0);
    func_0010D530(self+0x720);
    func_00443490(self+0x7A0);
    AT(u128,0x800)=0;
    AT(int,0x810)=0;
    AT(int,0x814)=1;
    AT(float,0x818)=1;
    AT(float,0x81C)=1;
    AT(int,0x820)=0;
    AT(int,0x824)=0;
    AT(int,0x828)=0;
    AT(void *,0x7F0)=D_006A31C0;
    func_004432CC(self+0x830);
    int count=BASE->partCount;
    BASE->partCount=count+1;
    u8 *slot = count*4 + self;
    *(void **)(slot+0x9C)=self+0x7A0;
    func_0010D13C(self+0x180,self,D_006BF9B0,1,1);
    func_0010D13C(self+0x260,self,D_006BF9B0,0,16);
    func_0010D13C(self+0x340,self,D_006BF9C8,1,1);
    func_0010D6D4(self+0x420,self,D_006C01F8,0);
    func_0010D6D4(self+0x4A0,self,D_006C0210,0);
    func_0010D6D4(self+0x520,self,D_006C0228,0);
    func_0010D6D4(self+0x5A0,self,D_006C0240,0);
    func_0010D6D4(self+0x620,self,D_006C0250,0);
    func_0010D6D4(self+0x6A0,self,D_006C0260,0);
    func_0010D6D4(self+0x720,self,D_006C0280,0);
    AT(int,0x124)=func_00103E60(self,D_006C0298,D_006C02A0);
    if (!func_001057F4()) {
        u8 *child=(u8 *)::operator new(0x1F0);
        func_0010E4CC(child,self,Octaword_fromText(D_006C02B0),D_00631098,2);
        AT(u8 *,0x128)=child;
        func_00276780(AT(u8 *,0x128),Octaword_fromText(D_006C02C0));
        AT(v4si,0x140)=Vec4(200,60,0,0);
    } else {
        u8 *child=(u8 *)::operator new(0x1F0);
        func_0010E4CC(child,self,Octaword_fromText(D_006C02F8),D_00631078,2);
        AT(u8 *,0x128)=child;
        AT(v4si,0x140)=Vec4(-200,60,0,0);
    }
    func_0010EFE0(AT(u8 *,0x128),D_006BFE10);
    BASE->f79=true;
    BASE->f7A=true;
    for (int i=0;i<2;++i) AT(float,0x170+4*i)=func_0036F4D4(D_00698E48);
    int manager=func_00271764();
    int found=func_003713F8(manager,Octaword_fromText(D_006C02D0)) & 255;
    bool force=false;
    if (D_006354EA[0]) force=D_006354E0[0]==0;
    found=force ? 1 : found;
    if (!found) {
        AT(int,0x828)=*(int *)&BASE->scenery=func_00103E60(self,D_006C0298,D_006C02A0);
        func_001043E8(self,1,1);
        if (!func_001057F4()) {
            v4si point=Vec4(-30,60,0,0);
            *(v4si *)&BASE->origin=point;
            func_00105FD4(point);
            func_001043E8(entities_find_0020B130(Octaword_fromText(D_006C0100)),14,1);
            func_00108990(D_006C02D8,0);
            AT(float,0x7C0)=0;
            AT(v4si,0x7B0)=Vec4(30,60,0,0);
            AT(v4sf,0x130)=normalize(Vec4(-0.5f,0,-1,0));
        } else {
            v4si point=Vec4(30,60,0,0);
            *(v4si *)&BASE->origin=point;
            func_00105FD4(point);
            func_001043E8(entities_find_0020B130(Octaword_fromText(D_006C0100)),14,1);
            func_00108990(D_006C02D8,0);
            AT(float,0x7C0)=0;
            AT(v4si,0x7B0)=Vec4(-30,60,0,0);
            AT(v4sf,0x130)=normalize(Vec4(0.5f,0,-1,0));
        }
    } else {
        *(int *)&BASE->scenery=0;
        AT(v4si,0x7B0)=AT(v4si,0x140);
        AT(int,0x7C0)=0;
        func_001043E8(self,3,1);
    }
    AT(int,0x178)=func_00103E60(self,D_006C0298,D_006C02E8);
    AT(float,0x17C)=21.f;
}

/* matching device: folder options -Os -G0 -fforce-addr */
#include "game/entity/boss_bossBase.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: EE ppacw for paired lanes */
static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: use ppacw for the EE operation. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: use ppacw for the EE operation. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* A vector whose z and w lanes are already packed. */
static inline s128 VecXY(v4si zw, f32 x, f32 y)
{
    v4si xy;
    /* matching device: use ppacw for the EE operation. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* A vector whose x and y lanes are already packed. */
static inline s128 VecZW(v4si xy, f32 z, f32 w)
{
    v4si zw;
    /* matching device: use ppacw for the EE operation. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

struct Name { u128 a,b; };
extern "C" {
Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(void *, const Name &, s128, int);
/* matching device: the result is stored as an integer. */
int func_00208F2C(const Name &);
void *_Znwj(unsigned);
void func_0010E4CC(void *, void *, const Name &, char *, int);
/* matching device: the name is passed by address here. */
int func_00275DD8(void *, const Name &);
/* matching device: the name is passed by address here. */
int func_00275E64(void *, const Name &);
/* matching device: the result is used as a pointer. */
void *func_001C3408();
/* matching device: pointer parameter and result here. */
void *func_00246F88(char *,void *);
int func_0010B1AC();
/* matching device: the result is a float row here. */
f32 *func_001C33A0(void *,int);
int func_0010F894(void *);
int func_00103E60(void *,char *,char *);
/* matching device: the fourth argument is an address here. */
void func_0010A7FC(void *,int,char *,char *,int);
/* matching device: the third argument is a string here. */
void func_0010E2FC(void *,int,char *);
void func_0010E024(void *,f32,f32,f32,void *,int,char *,void *);
void func_001081A8(void *,void *,void *);
/* matching device: integer third argument here. */
void func_0010A24C(void *,char *,int,f32);
/* matching device: integer third argument here. */
void func_001043E8(void *,int,int);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
extern f32 D_006C14E4;
void func_00108EB0(void *);
void func_0010A6C8(void *);
void func_0010A7A4(void *);
void func_0010B234(void *);
void func_0010C6E4(void *);
void func_0010CD14(void *);
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_00239624(void *);
void func_004432CC(void *);
void func_004434BC(void *);
void func_00482174(void *);
void func_00482288(void *);
extern char D_006310C8[];
extern char D_006A31C0[];
extern char D_006A3348[];
extern char D_006A34F0[];
extern char D_006A5210[];
extern char boss_TomoukiTestRobo_vtable[];
extern char D_006C1430[];
extern char D_006C1440[];
extern char D_006C1448[];
extern char D_006C1460[];
extern char D_006C1470[];
extern char D_006C1480[];
extern char D_006C1488[];
extern char D_006C1498[];
extern char D_006C14A8[];
extern char D_006C14B8[];
extern char D_006C14C8[];
extern char D_006C14D8[];
}
#define F(T,n) (*(T *)(self+(n)))
#define BASE ((boss_bossBase *)self)
extern "C" void boss_TomoukiTestRobo_construct(u8 *self)
{
    boss_bossBase_construct_base(self,Octaword_fromText(D_006C1430),Vec4(0,0,0,0),6);
    F(char *,0)=boss_TomoukiTestRobo_vtable;
    F(char *,0x124)=boss_TomoukiTestRobo_vtable+0x5C;
    F(char *,0x128)=boss_TomoukiTestRobo_vtable+0x80;
    /* matching device: empty member construction loop */
    int n=1;
    do { --n; } while (n!=-1);
    F(int,0x194)=0;
    F(int,0x198)=0;
    F(f32,0x19C)=1;
    F(int,0x1A0)=0;
    F(int,0x1A4)=0;
    func_0010A7A4(self+0x1A8);
    func_00482174(self+0x200);
    func_0010D3DC(self+0x230);
    func_0010D3DC(self+0x310);
    func_0010D3DC(self+0x3F0);
    func_0010D3DC(self+0x4D0);
    func_0010D3DC(self+0x5B0);
    func_0010D3DC(self+0x690);
    func_0010D3DC(self+0x770);
    func_0010D3DC(self+0x850);
    func_0010D3DC(self+0x930);
    func_0010D3DC(self+0xA10);
    func_0010C6E4(self+0xAF0);
    F(char *,0xAF0)=D_006A34F0;
    func_0010D530(self+0xB40);
    func_0010D530(self+0xBC0);
    func_0010D530(self+0xC40);
    func_0010D530(self+0xCC0);
    func_0010D530(self+0xD40);
    func_0010D530(self+0xDC0);
    func_0010D530(self+0xE40);
    func_0010D530(self+0xEC0);
    func_0010D530(self+0xF40);
    func_0010D530(self+0xFC0);
    func_0010D530(self+0x1040);
    func_0010D530(self+0x10C0);
    func_0010D530(self+0x1140);
    func_0010D530(self+0x11C0);
    func_0010D530(self+0x1240);
    func_0010D530(self+0x12C0);
    func_0010D530(self+0x1340);
    func_0010D530(self+0x13C0);
    func_0010D530(self+0x1440);
    func_0010D530(self+0x14C0);
    func_0010D530(self+0x1540);
    func_0010D530(self+0x15C0);
    func_0010D530(self+0x1640);
    func_0010D530(self+0x16C0);
    func_0010D530(self+0x1740);
    func_0010D530(self+0x17C0);
    func_0010D530(self+0x1840);
    func_0010D530(self+0x18C0);
    func_0010D530(self+0x1940);
    func_0010D530(self+0x19C0);
    func_0010D530(self+0x1A40);
    F(char *,0x1AC0)=D_006A3348;
    f32 zero=0.0f;
    F(f32,0x1AC4)=zero;
    F(f32,0x1ACC)=zero;
    F(f32,0x1AC8)=zero;
    F(bool,0x1AD4)=false;
    F(int,0x1AD0)=0;
    F(char *,0x1AE0)=D_006A31C0;
    F(s128,0x1AF0)=0;
    F(int,0x1B00)=0;
    F(int,0x1B04)=1;
    F(f32,0x1B08)=1;
    F(f32,0x1B0C)=1;
    F(int,0x1B10)=0;
    F(int,0x1B14)=0;
    F(int,0x1B18)=0;
    func_004434BC(self+0x1B20);
    func_004432CC(self+0x1BA0);
    F(int,0x1E30)=func_00208F2C(Octaword_fromText(D_006C1440));
    func_00108EB0(self+0x1E40);
    func_0010A6C8(self+0x2250);
    func_0010B234(self+0x2270);
    F(int,0x2274)=0;
    F(int,0x2278)=0;
    F(int,0x227C)=0;
    F(int,0x2280)=0;
    F(int,0x228C)=0;
    void *table=func_00246F88(D_006C1448,func_001C3408());
    f32 *row=func_001C33A0(table,func_0010B1AC());
    F(f32,0x20C)=row[11];
    F(f32,0x210)=row[8];
    F(f32,0x214)=row[9];
    F(f32,0x220)=row[10];
    F(f32,0x21C)=0.5f;
    F(f32,0x218)=10.f;
    v4si zeroPair;
    /* matching device: use ppacw for the EE operation; the unused row input
       keeps the shared zero pair after the row lookup. */
    __asm__("ppacw %0,%1,%1" : "=r"(zeroPair) : "r"(zero), "r"(row));
    F(s128,0x130)=VecXY(zeroPair,-20,zero);
    F(s128,0x150)=VecXY(zeroPair,20,zero);
    F(f32,0x140)=zero;
    F(f32,0x160)=zero;
    *(s128 *)&BASE->origin=VecZW(zeroPair,300,zero);
    *(s128 *)&BASE->direction=VecZW(zeroPair,-1,zero);
    void *model=_Znwj(0x1F0);
    func_0010E4CC(model,self,Octaword_fromText(D_006C1460),D_006310C8,21);
    BASE->model=model;
    func_00275DD8(BASE->model,Octaword_fromText(D_006C1470));
    func_00275E64(BASE->model,Octaword_fromText(D_006C1470));
    u8 *m=((u8 *)BASE->model);
    m[0xAC]=1;
    *(f32 *)(m+0xB4)=200;
    *(f32 *)(m+0xB0)=30;
    F(int,0x1B18)=func_0010F894(m);
    F(int,0x190)=func_00103E60(self,D_006C1480,D_006C1488);
    func_00239624(self+0x194);
    func_0010A7FC(self+0x1A8,F(int,0x190),D_006C1498,D_006A5210,2);
    BASE->f79=1;
    BASE->f7A=1;
    func_00482288(self);
    F(s128,0x180)=(s128)__builtin_mips5900_ppacw(zeroPair,zeroPair);
    F(bool,0x1E8)=1;
    F(bool,0x1EA)=1;
    F(f32,0x1EC)=zero;
    F(f32,0x1F0)=zero;
    void **list=(void **)(self+0x9C);
    int count=BASE->partCount;
    list[count]=self+0x1AC0;
    int second=count+1;
    list[second]=self+0x1B20;
    BASE->partCount=count+2;
    func_0010E2FC(self+0x94,1,D_006C14A8);
    f32 limit=D_006C14E4;
    func_0010E024(self+0x94,1,-limit,limit,self,1,D_006C14B8,self+0x210);
    func_0010E024(self+0x94,1,-limit,limit,self,1,D_006C14C8,self+0x214);
    func_001081A8(self+0x1AC0,self,self+0x94);
    func_0010A24C(self+0x1AC0,D_006C14D8,0,F(f32,0x20C));
    F(bool,0x1F4)=0;
    F(bool,0x1F5)=0;
    F(f32,0x1F8)=zero;
    func_001043E8(self,1,1);
    F(f32,0x1FC)=zero;
    BASE->f7B=1;
    func_0010CD14(self+0x1140);
    func_0010A73C(self+0x2250,1);
    func_0010A744(self+0x2250,1);
}

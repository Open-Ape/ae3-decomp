#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: the two half packs are asm ppacw so they keep the retail order. */
static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    /* matching device: keep the shared zero pair in s1 across the subobject initializers. */
    register v4si zw asm("s1");
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef struct { s128 a, b; } Name;

/* Layout inferred from the constructor calls and the stores to the object. */
typedef struct Obj {
    void *vt;
    u8 pad4[0xD8];
    void *fDC;
    u8 padE0[0x10];
    v4si pos;
    u8 pad100[0x24];
    f32 f124, f128;
    s32 f12C, f130, f134;
    u8 pad138[8];
    u8 a[0xE0], b[0xE0], c[0xE0], d[0xE0];
} Obj;

void func_0046154C(Obj *, s32);
void func_0010D3DC(void *);
void boss_bossBase_construct_base(Obj *, Name *, v4si, s32);
Name Octaword_fromText(const char *);
void func_001043E8(Obj *, s32, s32);
void *func_00103E60(Obj *, const char *, const char *);
extern u8 boss_LaserGoli2_vtable[];
extern const char D_006BB7D0[];
extern const char D_006BC958[];
extern const char D_006BC968[];

void boss_LaserGoli2_construct(Obj *p, s32 arg1, s32 arg2)
{
    f32 height = 20.0f;
    v4si zero = MakeVec4(0.0f, 0.0f, 0.0f, 0.0f);

    Name name = Octaword_fromText(D_006BC958);
    boss_bossBase_construct_base(p, &name, zero, 6);
    p->vt = boss_LaserGoli2_vtable;
    func_0010D3DC(p->a);
    func_0010D3DC(p->b);
    func_0010D3DC(p->c);
    func_0010D3DC(p->d);
    p->f130 = arg1;
    p->f134 = arg2;
    p->pos = MakeVec4(0.0f, height, 0.0f, 0.0f);
    p->f12C = 0;
    p->fDC = func_00103E60(p, D_006BB7D0, D_006BC968);
    p->f124 = height;
    p->f128 = 1.0f;
    func_0046154C(p, p->f12C);
    func_001043E8(p, 1, 1);
}

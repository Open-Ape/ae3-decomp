#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: the two half packs are asm ppacw so they keep the retail order. */
static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef struct { s128 a, b; } Name;

/* Field layout inferred from the three lookups and the packed position store. */
typedef struct Obj {
    void *vt;
    u8 pad4[0x75];
    u8 f79;
    u8 pad7A[0x62];
    void *fDC;
    u8 padE0[0x10];
    v4si pos;
    u8 pad100[0x24];
    f32 f124;
    void *f128, *f12C;
    s32 f130;
    u8 f134;
    u8 pad135[3];
    f32 f138, f13C;
} Obj;

void boss_bossBase_construct_base(Obj *, Name *, v4si, s32);
Name Octaword_fromText(const char *);
void func_001043E8(Obj *, s32, s32);
void *func_00103E60(Obj *, const char *, const char *);
extern u8 boss_Gimmic_vtable[];
extern const char D_006C3398[];
extern const char D_006C3428[];
extern const char D_006C3430[];
extern const char D_006C3448[];
extern const char D_006C3460[];

void boss_Gimmic_construct(Obj *p, s32 value)
{
    v4si zero = MakeVec4(0.0f, 0.0f, 0.0f, 0.0f);
    Name name = Octaword_fromText(D_006C3428);
    boss_bossBase_construct_base(p, &name, zero, 6);
    p->vt = boss_Gimmic_vtable;
    p->f130 = value;
    p->f128 = func_00103E60(p, D_006C3398, D_006C3430);
    p->fDC = func_00103E60(p, D_006C3398, D_006C3448);
    p->f12C = func_00103E60(p, D_006C3398, D_006C3460);
    p->f79 = 1;
    func_001043E8(p, 1, 1);
    p->f124 = 0.0f;
    p->f134 = 0;
    p->f138 = -161.0f;
    p->f13C = 15.0f;
    p->pos = MakeVec4(-161.0f, 71.0f, -78.0f, 0.0f);
}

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
typedef struct { u8 pad[0x30]; u8 f30; } Sub;

/* Layout inferred from the four subobject initializers, lookups and vector stores. */
typedef struct Obj {
    void *vt;
    u8 pad4[0x68];
    f32 f6C;
    u8 pad70[0x6C];
    Sub *fDC;
    u8 padE0[0x10];
    s128 pos;
    u8 pad100[0x50];
    s64 serial;
    Sub *f158, *f15C;
    f32 f160, f164;
    u8 pad168[8];
    v4si offset;
    u8 pad180[0x10];
    f32 f190, f194, f198, f19C, f1A0;
    u8 pad1A4[12];
    u8 ctrl[0xE0], a[0x80], b[0x80], c[0x80];
} Obj;

void boss_bossBase_construct_base(Obj *, Name *, v4si, s32);
Name Octaword_fromText(const char *);
void func_001043E8(Obj *, s32, s32);
Sub *func_00103E60(Obj *, const char *, const char *);
void func_0010D3DC(void *);
void func_0010D13C(void *, Obj *, const char *, s32, s32);
void func_0010D530(void *);
void func_0010D6D4(void *, Obj *, const char *, s32);
void func_0010CEF4(void *, s32);
extern u8 boss_Missile_006A4358_vtable[];
extern const char D_006BB650[], D_006BB7D0[], D_006BC8B8[];
extern const char D_006BC8C0[], D_006BC8D8[], D_006BC8F0[];
extern const char D_006BC908[], D_006BC910[], D_006BC928[];
extern s64 D_006A2F28;

static inline s64 NextSerial(void)
{
    return D_006A2F28++;
}

void boss_Missile_006A4358_construct(Obj *p, s128 pos, f32 value)
{
    v4si zero = MakeVec4(0.0f, 0.0f, 0.0f, 0.0f);
    Name name = Octaword_fromText(D_006BC8B8);
    boss_bossBase_construct_base(p, &name, zero, 6);
    p->vt = boss_Missile_006A4358_vtable;
    p->serial = NextSerial();
    func_0010D3DC(p->ctrl);
    func_0010D530(p->a);
    func_0010D530(p->b);
    func_0010D530(p->c);
    p->pos = pos;
    p->f190 = 9800.0f;
    p->f194 = 250.0f;
    p->f198 = 100.0f;
    p->f19C = 980.0f;
    p->f1A0 = -200.0f;
    func_0010D13C(p->ctrl, p, D_006BB650, 1, 1);
    func_0010CEF4(p->ctrl, 1);
    func_0010D6D4(p->a, p, D_006BC8C0, 0);
    func_0010D6D4(p->b, p, D_006BC8D8, 0);
    func_0010D6D4(p->c, p, D_006BC8F0, 0);
    func_001043E8(p, 1, 1);
    p->fDC = func_00103E60(p, D_006BB7D0, D_006BC908);
#ifndef VERSION_SCPS_15096
    p->fDC->f30 = 0;
#endif
    p->f158 = func_00103E60(p, D_006BB7D0, D_006BC910);
    p->f15C = func_00103E60(p, D_006BB7D0, D_006BC928);
    p->f6C = value;
    p->offset = MakeVec4(0.0f, 14.3f, 2000.0f, 0.0f);
    p->f160 = 1.0f;
    p->f164 = 0.0f;
}

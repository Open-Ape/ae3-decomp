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
typedef struct Sub { u8 pad0[0x33]; u8 b33; } Sub;
/* Offsets inferred from the base constructor, subobject initializers and final stores. */
typedef struct Obj {
    void *vt;
    u8 pad4[0xD8];
    Sub *fDC;
    u8 padE0[0x30];
    s128 f110;
    u8 pad120[4];
    f32 f124;
    u8 pad128[8];
    u8 f130[0x30];
    u8 f160[0xE0];
    s64 f240;
} Obj;

Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(Obj *, Name *, v4si, s32);
void func_0010732C(void *);
void func_0010D3DC(void *);
void func_0010D13C(void *, Obj *, void *, s32, s32);
void func_0010CD14(void *);
Sub *func_00103E60(Obj *, void *, void *);
void func_00107374(void *, const char *);
extern u8 boss_Explosion_vtable[];
extern u8 D_006BF978[];
extern u8 D_006C0298[];
extern char D_006C0D68[];
extern u8 D_006C0D78[];
extern const char D_006C0D88[];
extern s64 D_006A2F28;

static inline s64 NextSerial(void)
{
    return D_006A2F28++;
}

void boss_Explosion_construct(Obj *p)
{
    v4si zero = MakeVec4(0.0f, 0.0f, 0.0f, 0.0f);
    Name name = Octaword_fromText(D_006C0D68);
    boss_bossBase_construct_base(p, &name, zero, 6);
    p->vt = boss_Explosion_vtable;
    func_0010732C(p->f130);
    func_0010D3DC(p->f160);
    func_0010D13C(p->f160, p, D_006BF978, 2, 1);
    func_0010CD14(p->f160);
    p->fDC = func_00103E60(p, D_006C0298, D_006C0D78);
    p->fDC->b33 = 1;
    p->f110 = (s128)zero;
    p->f124 = 6.0f;
    p->f240 = NextSerial();
    func_00107374(p->f130, D_006C0D88);
}

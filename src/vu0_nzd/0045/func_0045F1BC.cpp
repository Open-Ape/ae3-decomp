/* matching device: -mvu0-use-vf1-vf31 enables the VU0 builtins, -mno-check-zero-division drops the checks on the grid index. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the unit W lane of the reciprocal square root. */
register v4sf vz asm("vf0");

/* matching device: the two half packs are asm ppacw so they keep the retail order. */
static inline v4sf MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}

static inline v4sf SetY(v4sf v, f32 y)
{
    v2di low;
    /* matching device: interleave the new y with the low half. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return (v4sf)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), low);
}

static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1)), v);
}

/* A three by three grid. A cleared cell stays empty. */
struct Cells { s32 v[9]; };

struct Obj {
    u8 pad0[0x158];
    s32 f158;
    u8 pad15C[0x2CD4];
    u8 f2E30, f2E31, f2E32;
};

extern "C" {
extern const Cells D_006BC828;
extern s32 D_0072DDA8;
s32 func_00105B30(s32 *, s32);
v4sf func_00359D08();
void *_Znwj(u32);
/* matching device: this caller passes a direction quadword that the matched definition in src/m2c/0045/boss_Missile_006A4358_construct.c does not declare (it is unused there); the retail call sets up that argument. */
void boss_Missile_006A4358_construct(void *, s128, s128, f32);

void func_0045F1BC(Obj *p)
{
    Cells cells = D_006BC828;
    s32 empty = D_0072DDA8;
    s32 count = 0;
    if (!p->f158) {
        cells.v[0] = p->f2E30;
        cells.v[1] = p->f2E31;
        cells.v[2] = p->f2E32;
        for (s32 i = 0; i < empty; i++)
            cells.v[func_00105B30(cells.v, 9)] = 0;
    }
    for (s32 i = 0; i < 9; i++) {
        if (cells.v[i]) {
            f32 x = (i % 3 - 1) * 20.0f;
            f32 z = (i / 3 - 1) * -20.0f;
            void *o = _Znwj(0x410);
            v4sf dir = Normalized(MakeVec4(0.0f, -1.0f, -1.0f, 0.0f));
            v4sf at = MakeVec4(x, 0.0f, z, 0.0f);
            v4sf off = SetY(func_00359D08(), 0.0f);
            off = __builtin_mips5900_vmulf(15, off, 5.0f, off);
            boss_Missile_006A4358_construct(o, (s128)__builtin_mips5900_vadd(15, at, off, at), (s128)dir, count++ * 0.2f);
        }
    }
}
}

/* func_001E7614: position setter called by func_001E7510 with (this, v, flag).
   p = this->0x18. Returns at once if p->0x244 >= 2, p->0x244 < p->0x284 and byte p->0x280 is 0.
   If flag is 0 and D_00635480 == 1, v is scaled by {1, 1.1428571, 1, 1} (VU0 vmul).
   Then, unless v is within 0.01 of p->0x260 on both x and y, p->0x260 = v, byte 0x270 = 1, word 0x290 = 0.
   Notes:
   - GetX is the game's one-line "sll x,x,0" lane helper; the y lane is rotated in with prot3w.
   - Near returns C++ bool (the andi 0xff on the && result).
   - The empty loop is a compiled-out debug trace (as FS_TRACE in func_001DB428): its LOOP_BEG/LOOP_END notes
     are a scheduling barrier between the two x-lane reads and the 0.01 load, which gives retail's order. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

#define TRACE() while (0) { }

static inline f32 GetX(v4si v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 GetY(v4si v) { return GetX(__builtin_mips5900_prot3w(v)); }

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef struct {
    u8 pad0[0x244];
    s32 f244;
    u8 pad248[0x260 - 0x248];
    v4si f260;
    u8 f270;
    u8 pad271[0x280 - 0x271];
    u8 f280;
    u8 pad281[3];
    s32 f284;
    u8 pad288[8];
    s32 f290;
} P_001E7614;

typedef struct {
    u8 pad0[0x18];
    P_001E7614 *f18;
} O_001E7614;

extern "C" s32 D_00635480;

static inline bool Near(v4si a, v4si b)
{
    f32 ax = GetX(a);
    f32 bx = GetX(b);
    TRACE();
    f32 e = 0.01f;
    return __builtin_fabsf(ax - bx) < e
        && __builtin_fabsf(GetY(a) - GetY(b)) < e;
}

#ifdef VERSION_SCPS_15096
extern "C" void func_001E7614(O_001E7614 *self, v4si v)
{
    P_001E7614 *p = self->f18;
    if (p->f244 >= 2 && p->f244 < p->f284 && !p->f280)
        return;
    p->f260 = v;
    p->f270 = 1;
}
#else
extern "C" void func_001E7614(O_001E7614 *self, v4si v, u8 flag)
{
    P_001E7614 *p = self->f18;

    if (p->f244 >= 2 && p->f244 < p->f284 && !p->f280)
        return;
    if (!flag && D_00635480 == 1) {
        v4sf b = (v4sf)Vec4(1.0f, 1.1428571f, 1.0f, 1.0f);
        v = (v4si)__builtin_mips5900_vmul(15, (v4sf)v, b, b);
    }
    if (!Near(p->f260, v)) {
        p->f260 = v;
        p->f270 = 1;
        p->f290 = 0;
    }
}
#endif

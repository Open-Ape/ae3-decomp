#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: ppacw asm helpers that build a vector constant from four floats in retail register order */
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Thing_00171E7C {
    u8 pad0[0x4C];
    s32 state;
};
struct Cfg_00171E7C {
    u8 pad0[0x254];
    s32 unk254;
};
struct Obj_00171E7C {
    u8 pad0[0x4];
    u8 *unk4;
    u8 pad8[0x10 - 0x8];
    Thing_00171E7C *thing;
    u8 pad14[0x30 - 0x14];
    Cfg_00171E7C *cfg;
    u8 pad34[0x70 - 0x34];
    v4sf pos;
};

extern "C" void func_0020CCB0(Thing_00171E7C *);
struct Vec { v4sf v; Vec(v4sf x) : v(x) {} };
extern "C" void func_0020A7C8(const Vec &, s32, s32, s32);
extern "C" void *func_00271764(void);
extern "C" void func_00371424(void *, void *, s32);
extern "C" void func_001728F8(void *, s32);

extern "C" s32 func_00171E7C(Obj_00171E7C *self, void *ctx)
{
    Thing_00171E7C *t = self->thing;
    if (t != 0) {
        func_0020CCB0(t);
        if (t->state == 4) {
            v4sf p = __builtin_mips5900_vadd(15, self->pos, (v4sf)Vec4(0.0f, 10.0f, 0.0f, 1.0f), p);
            s32 c = self->cfg->unk254;
            Vec v(p);
            func_0020A7C8(v, 0, c, 0);
            func_00371424(func_00271764(), self->unk4 + 0x10, 1);
            func_001728F8(ctx, 8);
        }
    }
    return 0;
}

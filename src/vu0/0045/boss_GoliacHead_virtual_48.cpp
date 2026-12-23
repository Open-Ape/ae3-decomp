#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v2di xy;
    v2di zw;
    /* matching device: ppacw lane packing */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

register v4sf vz asm("vf0");

struct boss_GoliacHead {
    u8 pad0[0x12C];
    f32 f12C;
    u128 v130;
    u128 v140;
};

extern "C" void func_00253FBC(s32, s32, s32);
extern "C" void func_002540E4(s32, u128, u128, u128, f32);
extern "C" void func_00254094(s32, f32);
extern "C" void func_00254280(s32);

extern "C" s32 boss_GoliacHead_virtual_48(boss_GoliacHead *self, s32 h)
{
    func_00253FBC(h, 0x100, 0x100);
    v4sf zero;
    zero = __builtin_mips5900_vsub(15, vz, vz, zero);
    v4sf up = (v4sf)MakeVec4(0.0f, 1.0f, 0.0f, 0.0f);
    v4sf down;
    down = __builtin_mips5900_vsub(15, zero, up, down);
    u128 b = self->v140;
    u128 a = self->v130;
    func_002540E4(h, a, b, (u128)down, 0.0f);
    func_00254094(h, self->f12C);
    func_00254280(h);
    return 1;
}

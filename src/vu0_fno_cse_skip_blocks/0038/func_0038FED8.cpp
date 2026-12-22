/* func_0038FED8: starts the textured quad effect that func_003900B8 draws. It resets the module, and when no effect
   is active it stores the owner and the requested effect number, picks a random effect (1-4) when the number is out
   of range, and resets the offsets, rotations and scales of the texture transform.
   MakeVec4 is the game's inline Vec4(x, y, z, w) (its out-of-line copy is func_0044BD3C). */
/* matching device: -fno-cse-skip-blocks forms the state address again after the random pick. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: the two half packs are asm ppacw because the builtin takes no floats. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

static inline u128 SplatVec4(f32 v)
{
    v4si vv;
    /* matching device: one half pack of a float, used for both halves. */
    __asm__("ppacw %0,%1,%2" : "=r"(vv) : "r"(v), "r"(v));
    return (u128)__builtin_mips5900_ppacw(vv, vv);
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct QuadEffect {
    u32 id;
    s32 active;
    s32 unk8;
    s32 owner;
    s32 unk10;
    s32 unk14;
};

extern "C" {
extern s32 D_00699D60;
extern QuadEffect D_00699D70;
extern Vec4 D_00699D90;    /* first offset */
extern Vec4 D_00699DA0[2]; /* rotation, scale */
extern Vec4 D_00699DC0;    /* second offset */
extern u8 D_00698E48[];
s32 func_0036F508(void *random, s32 min, s32 max);
void func_0038FFA8(void);
void func_0038FED8(s32 owner, u32 id);
}

void func_0038FED8(s32 owner, u32 id)
{
    func_0038FFA8();
    if (D_00699D70.active == 0) {
        D_00699D70.owner = owner;
        D_00699D70.id = id;

        u32 index = id - 1;
        bool valid = index < 4;
        u32 effect = index;
        if (!valid)
            effect = func_0036F508(D_00698E48, 0, 3) + 1;

        Vec4 zero = SplatVec4(0.0f);
        Vec4 one = MakeVec4(1.0f, 1.0f, 1.0f, 0.0f);
        D_00699D70.unk14 = 0;
        D_00699D70.unk10 = D_00699D60;
        D_00699D70.active = 1;
        D_00699D70.id = effect;
        D_00699DA0[1] = one;
        D_00699D90 = zero;
        D_00699DA0[0] = zero;
        D_00699DC0 = zero;
    }
}

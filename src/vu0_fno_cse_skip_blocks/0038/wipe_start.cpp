/* wipe_start: starts the textured quad effect that wipe_drawPicture draws. It resets the module, and when no effect
   is active it stores the owner and the requested effect number, picks a random effect (1-4) when the number is out
   of range, and resets the offsets, rotations and scales of the texture transform.
   MakeVec4 is the game's inline Vec4(x, y, z, w) (its out-of-line copy is simd_Vector_make). */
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
extern s32 wipe_time;
extern QuadEffect wipe_state;
extern Vec4 wipe_offset;    /* first offset */
extern Vec4 wipe_rotation[2]; /* rotation, scale */
extern Vec4 wipe_areaOffset;    /* second offset */
extern u8 gameRandom[];
s32 Random_int(void *random, s32 min, s32 max);
void wipe_stop(void);
void wipe_start(s32 owner, u32 id);
}

void wipe_start(s32 owner, u32 id)
{
    wipe_stop();
    if (wipe_state.active == 0) {
        wipe_state.owner = owner;
        wipe_state.id = id;

        u32 index = id - 1;
        bool valid = index < 4;
        u32 effect = index;
        if (!valid)
            effect = Random_int(gameRandom, 0, 3) + 1;

        Vec4 zero = SplatVec4(0.0f);
        Vec4 one = MakeVec4(1.0f, 1.0f, 1.0f, 0.0f);
        wipe_state.unk14 = 0;
        wipe_state.unk10 = wipe_time;
        wipe_state.active = 1;
        wipe_state.id = effect;
        wipe_rotation[1] = one;
        wipe_offset = zero;
        wipe_rotation[0] = zero;
        wipe_areaOffset = zero;
    }
}

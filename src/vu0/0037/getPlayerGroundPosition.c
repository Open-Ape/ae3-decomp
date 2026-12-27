#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: pack two scalar lanes without a stack conversion. */
static inline Words Pair(f32 x, f32 y)
{
    Words p;
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

/* Inferred from the hit byte at offset 44 and the returned quadword. */
typedef struct { u128 point; u8 pad[28]; u8 hit; } Result;
u128 *getPlayer(void);
u128 getPlayerPosition(void);
void LineHit_construct(Result *, u128, u128, s32, s32, s32);

/* Point on the ground under the player, looked for from 20 units above to 200 below; the origin if there is none. */
u128 getPlayerGroundPosition(void)
{
    /* matching device: -mvu0-use-vf1-vf31 exposes the architectural constant in vf0. */
    register Vec unit asm("vf0");
    Result r;
    /* matching device: both fallback paths write directly to the return register. */
    register u128 result asm("v0");
    if (getPlayer()) {
        Vec pos = (Vec)getPlayerPosition();
        f32 zero = 0.0f;
        /* matching device: share the upper two lanes in t6 for both offsets. */
        register Words zw asm("t6") = Pair(zero, 1.0f);
        Words down = Pair(zero, -200.0f);
        Words up = Pair(zero, 20.0f);
        Vec lower = (Vec)__builtin_mips5900_ppacw(zw, down);
        Vec upper = (Vec)__builtin_mips5900_ppacw(zw, up);
        LineHit_construct(&r,
            (u128)__builtin_mips5900_vadd(15, pos, upper, pos),
            (u128)__builtin_mips5900_vadd(15, pos, lower, pos),
            0, 0, 0);
        result = (u128)unit;
        if (r.hit)
            result = (u128)r.point;
    } else {
        result = (u128)unit;
    }
    return result;
}

#ifndef GAME_ENEMIES_GROUND_H
#define GAME_ENEMIES_GROUND_H

/*
 * The ground below a point. Nearly every file of the enemies has its own copies of three small functions made of this one, because they
 * stood as static functions in a header of the game.
 */

#include "game/enemies/action_vector.h"

/* What a line through the stage hits first. */
struct LineHit {
    u128 point;
    u8 unknown_10[0x1C];
    u8 found;
};

extern "C" void LineHit_construct(LineHit *out, Floats from, Floats to, s32 kinds, s32, s32);

static inline f32 heightOf(m2c_ee_v4si point)
{
    f32 y;
    /* matching device: moves y to a float register. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w(point)));
    return y;
}

static inline s128 withHeight(m2c_ee_v4si point, f32 y)
{
    m2c_ee_v4si xy;
    /* matching device: puts the bits of y behind x. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(point));
    return (s128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((m2c_ee_v2di)point, (m2c_ee_v2di)point), (m2c_ee_v2di)xy);
}

/* The point moved up or down to the ground, if there is ground at most this height above or below it. Otherwise the point itself. */
static inline s128 groundNear(const s128 *point, f32 height)
{
    Floats up, offset, from, to;
    LineHit hit;

    /* (0, 1, 0, 1) from the constant (0, 0, 0, 1) */
    up = __builtin_mips5900_vsub(13, unitW, unitW, up);
    up = __builtin_mips5900_vaddbc(2, unitW, unitW, 8, up);
    offset = __builtin_mips5900_vmulf(15, up, height, up);
    to = __builtin_mips5900_vsub(15, (Floats)*point, offset, offset);
    from = __builtin_mips5900_vadd(15, (Floats)*point, offset, offset);
    LineHit_construct(&hit, from, to, 0, 0, 0);
    if (hit.found)
        return withHeight((m2c_ee_v4si)*point, heightOf((m2c_ee_v4si)hit.point));
    return *point;
}

#endif

#include "common.h"

typedef float Vec4 __attribute__((vector_size(16)));
typedef int Words __attribute__((mode(V4SI)));
typedef long Halves __attribute__((mode(V2DI)));

typedef struct {
    Words point;
    u8 fields[0x1C];
    u8 hit;
} ProbeResult;

extern void LineHit_construct(ProbeResult *out, Vec4 start, Vec4 end, s32, s32, s32);

/* Keep X, Z and W from the input and insert the hit position's Y bits. */
static inline Words replace_y(Words point, Words hit)
{
    Words low;
    register Words rotated asm("t7") = __builtin_mips5900_prot3w(hit);
    s32 y;
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(rotated));
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "0"(point));
    return (Words)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Halves)point, (Halves)point), (Halves)low);
}

static inline Words probe_vertical(const Words *point, f32 height, s32 option, int start_above_point)
{
    register Vec4 unit asm("vf0");
    Vec4 axis, delta, start, end;
    ProbeResult result;

    /* The two masked writes define all four lanes before the axis is used. */
    __asm__("" : "=j"(axis));
    axis = __builtin_mips5900_vsub(13, unit, unit, axis);
    axis = __builtin_mips5900_vaddbc(2, unit, unit, 8, axis);
    delta = __builtin_mips5900_vmulf(15, axis, height, axis);
    end = __builtin_mips5900_vsub(15, (Vec4)*point, delta, delta);
    start = start_above_point ? __builtin_mips5900_vadd(15, (Vec4)*point, delta, delta) : (Vec4)*point;
    LineHit_construct(&result, start, end, option, 0, 0);
    if (result.hit)
        return replace_y(*point, result.point);
    return *point;
}

/* Traces from 10 units above the point to 10 below for the smoke effect, keeping the original height on a miss. */
Words flyingAttack_findGround(const Words *point)
{
    return probe_vertical(point, 10.0f, 0, 1);
}

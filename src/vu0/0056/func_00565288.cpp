#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 gives access to the VU constant. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

static inline Vec normalize(Vec dir)
{
    Vec sq = __builtin_mips5900_vmul(15, dir, dir, dir);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    sq = __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
    return __builtin_mips5900_vmulf(15, dir, inv, dir);
}

extern "C" {
Vec func_00359D80(void);
f32 func_004748AC(Vec, Vec);
s128 func_004C1B3C(void *, s128, s128, void **);

Vec func_00565288(void *self, Vec from, s128 pos, void *map, void **hit)
{
    s32 tries = 4;
    Vec d = normalize(__builtin_mips5900_vsub(15, (Vec)pos, from, from));
    do {
        s128 sample = (s128)func_00359D80();
        f32 dot = func_004748AC((Vec)sample, (Vec)d);
        Vec offset = __builtin_mips5900_vmulf(15, (Vec)sample, 200.0f, (Vec)sample);
        if (dot < -0.5f)
            continue;
        Vec end = __builtin_mips5900_vadd(15, (Vec)pos, offset, offset);
        Vec point = (Vec)func_004C1B3C(map, (s128)pos, (s128)end, hit);
        Vec delta = __builtin_mips5900_vsub(15, (Vec)point, (Vec)pos, (Vec)pos);
        if (func_004748AC(delta, delta) > 10000.0f) {
            Vec a = __builtin_mips5900_vmulf(15, (Vec)point, 0.9f, (Vec)point);
            Vec b = __builtin_mips5900_vmulf(15, (Vec)pos, 1.0f - 0.9f, (Vec)pos);
            return __builtin_mips5900_vadd(15, b, a, b);
        }
        --tries;
    } while (tries != 0);
    return (Vec)pos;
}
}

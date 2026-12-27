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
Vec randomHorizontalDirection(void);
f32 Vector_dot(Vec, Vec);
s128 navTriangle_followLine(void *, s128, s128, void **);

/* Finds a reachable next point more than about 90 units away without turning back sharply; returns the old point after
 * four failures. */
Vec monkey_HoverProcess_chooseNextPoint(void *self, Vec from, s128 pos, void *map, void **hit)
{
    s32 tries = 4;
    Vec d = normalize(__builtin_mips5900_vsub(15, (Vec)pos, from, from));
    do {
        s128 sample = (s128)randomHorizontalDirection();
        f32 dot = Vector_dot((Vec)sample, (Vec)d);
        Vec offset = __builtin_mips5900_vmulf(15, (Vec)sample, 200.0f, (Vec)sample);
        if (dot < -0.5f)
            continue;
        Vec end = __builtin_mips5900_vadd(15, (Vec)pos, offset, offset);
        Vec point = (Vec)navTriangle_followLine(map, (s128)pos, (s128)end, hit);
        Vec delta = __builtin_mips5900_vsub(15, (Vec)point, (Vec)pos, (Vec)pos);
        if (Vector_dot(delta, delta) > 10000.0f) {
            Vec a = __builtin_mips5900_vmulf(15, (Vec)point, 0.9f, (Vec)point);
            Vec b = __builtin_mips5900_vmulf(15, (Vec)pos, 1.0f - 0.9f, (Vec)pos);
            return __builtin_mips5900_vadd(15, b, a, b);
        }
        --tries;
    } while (tries != 0);
    return (Vec)pos;
}
}

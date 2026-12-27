/* matching device: enable VU0 and use -fno-schedule-insns for the two loops. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* Field roles inferred from the four distances and their weighted updates. */
typedef struct {
    u8 pad[0x40];
    Vec points[4];
    f32 weights[4];
    u8 pad90[0x200];
    s32 flags;
} Object;

f32 Vector_dot(s128, s128);

/* Makes the robot rock: throws its corners up, strongest near the place of a hit or an explosion, which is given
 * relative to the body. */
void MGSMetalBody_pushCorners(Object *self, s128 pos, f32 amount)
{
    f32 distances[4];
    /* matching device: start with zero in f0 before moving it into the accumulator. */
    register f32 temp asm("$f0") = 0.0f;
    asm("" : "+f"(temp));
    f32 sum = temp;
    Vec *p = self->points;
    /* matching device: preserve the first loop count and cursor across the calls. */
    register s32 i asm("s1") = 3;
    register f32 *d asm("s2") = distances;
    f32 *weight = self->weights;
    /* matching device: keep the counter and cursor distinct from the weight base. */
    asm("" : "+r"(i), "+r"(d));
    do {
        Vec v = *p++;
        Vec delta = __builtin_mips5900_vsub(15, (Vec)pos, v, v);
        f32 length = __builtin_sqrtf(Vector_dot((s128)delta, (s128)delta));
        f32 square = length * length;
        *d++ = length;
        sum += square;
    } while (--i >= 0);

    temp = __builtin_sqrtf(sum);
    f32 *cursor = distances;
    /* matching device: use t6 for the count while t7 walks the four distances. */
    register s32 j asm("t6") = 3;
    f32 scale;
    /* matching device: copy the square root after setting up the second loop. */
    asm("mov.s %0,%1" : "=f"(scale) : "f"(temp), "r"(cursor));
    do {
        f32 prev = *weight;
        f32 k = 1.0f - *cursor / scale;
        f32 change = amount * k;
        *cursor++ = k;
        *weight++ = prev + change;
    } while (--j >= 0);
    self->flags = 15;
}

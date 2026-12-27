/* matching device: -O2 schedules the square roots and the component stores in each branch. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef union {
    struct { f32 x, y, z, w; };
    v4sf vector;
} Vec;

void vu0_crossProduct(v4sf *, v4sf *, v4sf *);

/* The normalized perpendicular and the final cross product suggest a basis. */
void i3d_makePerpendicularAxes(Vec *out, Vec *other, Vec *in)
{
    f32 x = in->x;
    f32 y = in->y;

    if (__builtin_fabsf(y) <= __builtin_fabsf(x)) {
        f32 z = in->z;
        /* matching device: leave f0 free for the numerator. */
        register f32 sq asm("$f2") = x * x + z * z;
        out->y = 0.0f;
        f32 scale = 1.0f / __builtin_sqrtf(sq);
        /* matching device: keep the numerator live through the division. */
        asm("" : "+f"(scale) : "f"(1.0f));
        out->x = -z * scale;
        out->z = in->x * scale;
    } else {
        f32 z = in->z;
        /* matching device: reuse f1 for the length on the YZ path. */
        register f32 sq asm("$f1") = y * y + z * z;
        out->x = 0.0f;
        f32 scale = 1.0f / __builtin_sqrtf(sq);
        /* matching device: reload z after clearing the X component. */
        out->y = *(volatile f32 *)&in->z * scale;
        /* matching device: reuse the length register for the last input. */
        register f32 last asm("$f1") = in->y;
        out->z = -last * scale;
    }
    vu0_crossProduct(&other->vector, &in->vector, &out->vector);
}

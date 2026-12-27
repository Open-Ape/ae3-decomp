#include "common.h"

/* The vector operations and final loads at offset 12 suggest four floats. */
typedef struct { f32 x, y, z, w; } Vec;

void vu0_scaleVector(Vec *, const Vec *, f32);
void vu0_addVectors(Vec *, const Vec *, const Vec *);
f32 vu0_dotProduct(const Vec *, const Vec *);
s32 i3d_testCylinderSphere(const Vec *, const Vec *, const Vec *);
s32 i3d_intersectCenteredCylinderLine(const Vec *, s32, const Vec *, const Vec *, f32 *, f32 *, f32, f32);

/* Tells whether a sphere touches a cylinder on its way between two points. */
s32 i3d_testCylinderSphereAlongSegment(const Vec *origin, const Vec *delta, const Vec *other, s32 last)
{
    Vec center __attribute__((aligned(16)));
    f32 lo, hi;
    static const f32 value = 0.5f;
    s32 result;
    s32 hit = i3d_testCylinderSphere(origin, delta, other);
    /* matching device: hold the half-scale address in t6 and leave t7 for the result. */
    register const f32 *ptr asm("t6") = &value;
    asm("" : "+r"(ptr));
    f32 half = *ptr;
    if (hit) {
        result = 1;
        goto done;
    }

    vu0_scaleVector(&center, delta, half);
    vu0_addVectors(&center, &center, origin);
    f32 distance = __builtin_sqrtf(vu0_dotProduct(delta, delta));
    if (!i3d_intersectCenteredCylinderLine(other, last, &center, delta, &lo, &hi,
                       distance + (other->w + other->w), origin->w + other->w) ||
        lo > 1.0f || hi < 0.0f)
        result = 0;
    else
        result = 1;

done:
    return result;
}

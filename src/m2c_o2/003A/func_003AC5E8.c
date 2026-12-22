#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
f32 func_003AC2F8(const Vector, const Vector);
void func_003BDCC0(Vector, const Vector, f32);
void func_003BDDE0(Vector, const Vector, const Vector, f32);

/* Linear blend of two quaternions along the shorter arc. */
void func_003AC5E8(Vector out, const Vector a, const Vector b, f32 t)
{
    if (func_003AC2F8(a, b) < 0.0f) {
        Vector negated;
        func_003BDCC0(negated, a, -1.0f);
        func_003BDDE0(out, negated, b, t);
    } else {
        func_003BDDE0(out, a, b, t);
    }
}

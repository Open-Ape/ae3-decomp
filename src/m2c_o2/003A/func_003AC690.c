#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
f32 acosf(f32);
f32 sinf(f32);
f32 func_003AC2F8(const Vector, const Vector);
void func_003AC348(Vector, const Vector);
void func_003BDCC0(Vector, const Vector, f32);
void func_003BDD38(Vector, const Vector, const Vector);
void func_003BDDE0(Vector, const Vector, const Vector, f32);

void func_003AC690(Vector out, const Vector a, const Vector b, f32 t)
{
    f32 d = func_003AC2F8(a, b);
    if (d < -0.9f || d > 0.9f) {
        func_003BDDE0(out, a, b, t);
    } else {
        Vector x, y;
        f32 angle = acosf(d);
        f32 inv = 1.0f / sinf(angle);
        f32 left = sinf(angle * t) * inv;
        f32 right = sinf(angle * (1.0f - t)) * inv;
        func_003BDCC0(x, a, left);
        func_003BDCC0(y, b, right);
        func_003BDD38(out, x, y);
    }
    func_003AC348(out, out);
}

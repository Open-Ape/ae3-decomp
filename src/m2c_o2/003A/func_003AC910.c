#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
void func_003AC690(Vector, const Vector, const Vector, f32);

void func_003AC910(Vector out, const Vector a, const Vector b, const Vector c, const Vector d, f32 t)
{
    Vector x, y;
    func_003AC690(x, a, b, t);
    /* Reuse a shared input only when all four components compare equal to themselves. */
    if (!(c == d && c[3] == c[3] && c[0] == c[0] && c[1] == c[1] && c[2] == c[2])) {
        func_003AC690(y, c, d, t);
        func_003AC690(out, y, x, (t + t) * (1.0f - t));
    } else {
        func_003AC690(out, c, x, (t + t) * (1.0f - t));
    }
}

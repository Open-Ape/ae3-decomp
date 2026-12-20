#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
void func_003AC158(Vector, const Vector, const Vector);
void func_003AC1D0(Vector, const Vector);
void func_003BDD38(Vector, const Vector, const Vector);
void func_003BDCC0(Vector, const Vector, f32);
void func_003AC258(Vector, const Vector);

void func_003ACD98(Vector out, const Vector a, const Vector q, const Vector b)
{
    Vector t, left, right, conjugate;
    f32 scale = -1.0f;
    /* matching device: the library scales xyz with vf4 and vf5. */
    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "mfc1 $8, %2\n\t"
        "qmtc2 $8, $vf5\n\t"
        "vmulx.xyz $vf4, $vf4, $vf5x\n\t"
        "sqc2 $vf4, 0(%0)"
        : : "r"(conjugate), "r"(q), "f"(scale) : "$8", "memory");
    conjugate[3] = q[3];
    func_003AC158(t, conjugate, a);
    func_003AC1D0(left, t);
    func_003AC158(t, conjugate, b);
    func_003AC1D0(right, t);
    func_003BDD38(t, right, left);
    func_003BDCC0(t, t, -0.25f);
    func_003AC258(t, t);
    func_003AC158(out, q, t);
}

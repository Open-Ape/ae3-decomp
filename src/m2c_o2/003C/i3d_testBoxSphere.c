#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
void vu0_subtractVectors(Vector, const Vector, const Vector);

/* matching device: the library takes the absolute value of all four lanes on VU0. */
static inline void Absolute(Vector dst, const Vector src)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "vabs.xyzw $vf5, $vf4\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(dst), "r"(src) : "memory");
}

/* matching device: multiply the two vectors lane by lane in vf1 through vf3. */
static inline void Product(Vector dst, const Vector a, const Vector b)
{
    __asm__ volatile(
        "lqc2 $vf1, 0(%1)\n\t"
        "lqc2 $vf2, 0(%2)\n\t"
        "vmul.xyzw $vf3, $vf1, $vf2\n\t"
        "sqc2 $vf3, 0(%0)"
        : : "r"(dst), "r"(a), "r"(b) : "memory");
}

/* The subtraction uses the third argument. The second slot is unused.
   The fourth lane supplies the radius in the distance tests. */
s32 i3d_testBoxSphere(const Vector position, const Vector unused, const Vector extent)
{
    Vector p, d, sq;
    Absolute(p, position);
    vu0_subtractVectors(d, p, extent);
    if (d[0] <= 0.0f) {
        if (d[1] <= 0.0f) {
            if (d[2] <= 0.0f)
                return 1;
            return d[2] <= p[3];
        }
        if (d[2] <= 0.0f)
            return d[1] <= p[3];
        d[3] = p[3];
        Product(sq, d, d);
        return sq[1] + sq[2] <= sq[3];
    }
    if (d[1] <= 0.0f) {
        if (d[2] <= 0.0f)
            return d[0] <= p[3];
        d[3] = p[3];
        Product(sq, d, d);
        return sq[0] + sq[2] <= sq[3];
    }
    d[3] = p[3];
    Product(sq, d, d);
    if (d[2] <= 0.0f)
        return sq[0] + sq[1] <= sq[3];
    return sq[0] + sq[1] + sq[2] <= sq[3];
}

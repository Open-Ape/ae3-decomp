/* matching device: enable VU0 for the three plane tests. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
f32 func_0049E974(v4si);

/* The three planes and their sign flags are inferred from the dot products
 * and from the two masks consumed by the caller. */
s32 func_001866C0(void *self, const Vec *point, const Vec *planes, s32 *positive)
{
    f32 distance;
    const s32 *sign;
    s32 *mask;
    s32 i;
    const Vec *plane;
    s32 negative;
    /* matching device: preserve the point address in s5 for all three tests. */
    register const Vec *position asm("s5");

    *positive = 0;
    sign = (const s32 *)(planes + 3);
    i = 0;
    plane = planes;
    /* matching device: initialize the second mask through the return register. */
    {
        register s32 zero asm("v0") = 0;
        __asm__("" : "+r"(zero));
        negative = zero;
    }
    mask = positive;
    /* matching device: defer the point move until after initializing the masks. */
    __asm__ volatile("" : : "r"(point));
    position = point;

    do {
        Vec axis = *plane;
        Vec sample = *position;
        /* matching device: pass the original vector directly to the W accessor. */
        v4si input;
        __asm__("qmfc2 %0,%1" : "=r"(input) : "j"(axis));

        Vec product = __builtin_mips5900_vmul(15, axis, sample, axis);
        Vec xy = __builtin_mips5900_vaddbc(11, product, product, 2, product);
        Vec xyz = __builtin_mips5900_vaddbc(15, xy, xy, 4, xy);
        /* matching device: extract the dot product without numeric conversion. */
        __asm__("sll %0,%1,0" : "=r"(distance) : "r"((s128)xyz));
        distance += func_0049E974(input);
        if (distance < 0.0f) {
            if (*sign >= 0)
                *mask |= 1 << i;
            else
                negative |= 1 << i;
        }
        ++i;
        ++sign;
        ++plane;
    } while (i < 3);
    return negative;
}

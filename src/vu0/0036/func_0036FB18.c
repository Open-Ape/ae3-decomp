/* matching device: enable VU0 vector registers with -mvu0-use-vf1-vf31. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef struct {
    v4sf basis[8];
    v4sf output[2];
    void *coeff;
    f32 t;
    s32 flags;
} Curve;

v4sf func_0036F8C8(Curve *);

static inline f32 length3(v4sf value)
{
    v4sf square = __builtin_mips5900_vmul(15, value, value, value);
    v4sf xy = __builtin_mips5900_vaddbc(11, square, square, 2, square);
    v4sf sum = __builtin_mips5900_vaddbc(15, xy, xy, 4, xy);
    f32 x, length;
    /* matching device: extract the low lane without converting it. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"((s128)sum));
    /* matching device: preserve the EE square root latency. */
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(length) : "f"(x));
    return length;
}

f32 func_0036FB18(Curve *curve, f32 distance)
{
    /* matching device: preserve the remaining distance across the curve evaluation. */
    register f32 remaining asm("$f20") = distance;
    f32 result = distance;
    if (!(curve->t >= 1.0f)) {
advance:
        result = 0.0f;
        if (remaining > 0.0f) {
            v4sf tangent;
            f32 length, t, next;
            if (curve->flags & 2) {
                tangent = curve->output[1];
            } else {
                tangent = func_0036F8C8(curve);
            }
            length = length3(tangent);
            /* matching device: stage the distance for one eighth of the curve in f2. */
            register f32 staged asm("$f2") = length * 0.125f;
            /* matching device: keep the limit separate from the remaining distance. */
            __asm__("" : "+f"(staged));
            f32 limit = staged;
            /* matching device: keep the parameter load after the length computation. */
            while (0) {}
            t = curve->t;
            if (remaining <= limit) {
                /* matching device: keep the partial step in f1. */
                register f32 step asm("$f1") = remaining / length;
                /* matching device: retain the quotient until the addition. */
                __asm__("" : "+f"(step));
                next = t + step;
                remaining = 0.0f;
            } else {
                remaining -= limit;
                next = t + 0.125f;
            }
            if (!(next >= 1.0f)) {
                curve->t = next;
                curve->flags = 0;
                goto advance;
            }
            curve->flags = 0;
            curve->t = 1.0f;
            result = remaining + (next - 1.0f) * length;
        }
    }
    return result;
}

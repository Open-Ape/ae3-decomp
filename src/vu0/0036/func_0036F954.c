/* matching device: enable VU0 vector registers with -mvu0-use-vf1-vf31. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* Field layout follows the cached tangent and the parameter updates. */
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
    f32 x;
    /* matching device: extract the low lane without converting it. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"((s128)sum));
    return __builtin_sqrtf(x);
}

static inline u8 advance(Curve *curve, f32 step)
{
    curve->flags = 0;
    curve->t += step;
    if (curve->t >= 1.0f) {
        curve->t = 1.0f;
        return 1;
    }
    return 0;
}

s32 func_0036F954(Curve *curve, f32 distance)
{
    /* matching device: keep the zero used by both endpoint tests in f2. */
    register f32 zero asm("$f2") = 0.0f;
    /* matching device: keep this copy live across the upper limit load. */
    asm("" : "+f"(zero));
    if (curve->t <= zero && distance < zero) {
        return 1;
    }
    if (curve->t >= 1.0f && distance > zero) {
        s32 done = 1;
        /* matching device: share the return block with the lower endpoint. */
        asm("" : "+r"(done));
        return done;
    }
    for (;;) {
        v4sf tangent = (curve->flags & 2) ? curve->output[1] : func_0036F8C8(curve);
        f32 length = length3(tangent);
        f32 limit = length * 0.125f;
        f32 magnitude;
        /* matching device: schedule the absolute value after the step constant. */
        asm("abs.s %0,%1" : "=f"(magnitude) : "f"(distance));
        if (!(magnitude <= limit)) {
            if (distance < 0.0f) {
                if (advance(curve, -0.125f)) {
                    return 1;
                }
                distance += limit;
            } else {
                if (advance(curve, 0.125f)) {
                    return 1;
                }
                distance -= limit;
            }
        } else {
            /* matching device: form the upper bound only on the partial step path. */
            asm("");
            return advance(curve, distance / length);
        }
    }
}

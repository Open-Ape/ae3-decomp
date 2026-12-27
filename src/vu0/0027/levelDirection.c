#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

/* matching device: insert a scalar zero in the Y lane before normalization */
static inline v4sf flatten(v4si x)
{
    v4si lo;
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(0), "r"(x));
    return (v4sf)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)x, (v2di)x), (v2di)lo);
}

extern const f32 levelDirection_shortest;

void levelDirection(v4sf *out, const v4si *in)
{
    v4sf v = flatten(*in), d;
    f32 x, length;
    d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);

    /* matching device: transfer the low word through t5 before loading the threshold address. */
    register s128 bits asm("t5") = (s128)d;
    asm("sll %0,%1,0" : "=r"(x) : "r"(bits));
    /* matching device: keep the address live across the square root latency. */
    register const f32 *limit asm("t5") = &levelDirection_shortest;
    asm("" : "+r"(limit) : "f"(x));
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(length) : "f"(x), "r"(limit) : "memory");

    const f32 *threshold = limit;
    if (*threshold < length) {
        f32 scale;
        /* matching device: preserve the divide latency and use a separate result register. */
        asm("nop\n\tnop\n\tdiv.s %0,%1,%2" : "=&f"(scale) : "f"(1.0f), "f"(length));
        /* matching device: transfer the scale to the low lane for broadcast. */
        register s128 factor asm("t5");
        asm("mfc1 %0,%1" : "=r"(factor) : "f"(scale));
        *out = __builtin_mips5900_vmulbc(15, v, (v4sf)factor, 1, v);
    }
}

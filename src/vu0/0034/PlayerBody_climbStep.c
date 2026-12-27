#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: interleave the new Y word without converting its float bits. */
static inline Vec setY(Vec v, f32 y)
{
    s128 lo;
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), lo);
}

/* matching device: -mvu0-use-vf1-vf31 enables the masked VU0 operations. */
static inline Vec dot3(Vec a, Vec b)
{
    Vec r = __builtin_mips5900_vmul(15, a, b, a);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    return __builtin_mips5900_vaddbc(15, r, r, 4, r);
}

/* Inferred from the vector normalization, position update and counter reset. */
typedef struct {
    u8 pad[0x210];
    Vec direction;
    u8 pad220[0x570];
    Vec position;
    u8 pad7A0[0xFC];
    s32 timer;
} Object;

extern u8 *playerSettings;

void PlayerBody_climbStep(Object *self)
{
    if (*(f32 *)(playerSettings + 0xEC) < self->timer) {
        /* matching device: vf0.w supplies 1 for the reciprocal square root. */
        register Vec unit asm("vf0");
        /* matching device: keep the input in vf1 while vf3 holds the squared length and then the result. */
        register Vec v asm("vf1") = self->direction;
        register Vec d asm("vf3") = dot3(v, v);
        register Vec n asm("vf3") = __builtin_mips5900_vmulf(
            15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
        __asm__("" : "+j"(n) : "j"(v));

        /* matching device: prepare both constants before loading the position. */
        f32 scale = 1.0f;
        f32 height = 7.0f;
        while (0) {}
        Vec p = self->position;
        self->timer = 0;

        /* matching device: transfer the low word to vf1.x for the broadcast multiply. */
        register Vec one asm("vf1");
        __asm__ volatile("qmtc2.ni %1,%0" : "=j"(one) : "r"(scale));
        Vec step = __builtin_mips5900_vmulbc(15, n, one, 1, one);
        step = setY(step, height);
        self->position = __builtin_mips5900_vadd(15, p, step, p);
    }
}

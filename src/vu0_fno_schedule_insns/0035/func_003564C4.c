/* matching device: -Os -G0 -mvu0-use-vf1-vf31 -fno-schedule-insns for the instruction schedule. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

static inline Words SetY(Words value, f32 y)
{
    Words low;
    /* matching device: insert the new Y lane while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(value));
    Double hi = __builtin_mips5900_pcpyud((Double)value, (Double)value);
    return (Words)__builtin_mips5900_pcpyld(hi, (Double)low);
}

static inline f32 LengthX(Vec v)
{
    f32 x;
    /* matching device: read the low lane of the sum of squares. */
    __asm__("sll %0,%1,0" : "=r"(x) : "0"(v));
    return __builtin_sqrtf(x);
}

/* The vector copies and separate height fields suggest a planar position. */
typedef struct {
    f32 x, z;
    u8 pad[8];
    Words position, previous, next;
    f32 offsetX, offsetZ;
    f32 field48;
    f32 height, previousHeight, nextHeight;
} Motion;

f32 func_0044C3A8(Vec);

s32 func_003564C4(Motion *self, Vec center, f32 radius)
{
    /* matching device: vf0 holds the constant vector (0, 0, 0, 1). */
    register Vec z asm("vf0");
    Vec pos = (Vec)SetY(self->position, self->height);
    /* matching device: retain the difference in vf3 for normalization. */
    register Vec v asm("vf3") = __builtin_mips5900_vsub(15, center, pos, center);

    /* matching device: retain the squared distance in vf2. */
    register Vec d asm("vf2") = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    /* matching device: keep the horizontal sum live through the comparison. */
    __asm__("" : "+j"(d));
    int adjust = 1;
    if (!(LengthX(d) < radius))
        adjust = 0;
    if ((u8)adjust) {
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(z, 8, d, 1));
        d = __builtin_mips5900_vmulf(15, v, inv, d);
        /* matching device: delay the radius transfer until normalization. */
        asm("mfc1 %0,%1" : "=r"(radius) : "f"(radius), "j"(d));
        f32 zero;
        /* matching device: clear the saved scalar after the radius has left the FPU. */
        asm("mtc1 $0,%0" : "=f"(zero) : "r"(radius));
        /* matching device: deliver the scaled direction in vf1. */
        register Vec scaled asm("vf1") = __builtin_mips5900_vmulf(15, d, radius, d);

        s128 result = (s128)__builtin_mips5900_vsub(15, center, scaled, scaled);
        /* matching device: keep the full point in a0 for the height call. */
        register s128 out asm("a0") = result;
        /* matching device: extract the adjusted point before replacing Y. */
        asm("" : "+r"(out));
        self->x = self->z = zero;
        Words flat = SetY((Words)out, zero);
        self->previous = flat;
        self->position = flat;
        self->next = flat;
        f32 height = func_0044C3A8((Vec)out);
        self->offsetX = zero;
        self->nextHeight = self->height = self->previousHeight = height;
        self->offsetZ = zero;
        return 1;
    }
    return 0;
}

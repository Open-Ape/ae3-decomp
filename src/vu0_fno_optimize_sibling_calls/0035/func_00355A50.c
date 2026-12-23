#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

static inline f32 GetX(v4sf v)
{
    f32 f;
    /* matching device: read the low word as a float without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 LengthSq(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return GetX(d);
}

void func_003559C8(s128 *self, s128 dir, f32 (*curve)(f32), f32 scale);
f32 func_0057F63C(f32);

void func_00355A50(s128 *self, v4sf v, f32 argf0)
{
    /* matching device: build the direction in the argument register of the call. */
    register s128 dir asm("a1");
    f32 zero = 0.0f;
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);

    if (__builtin_sqrtf(LengthSq(v)) == zero) {
        dir = *self;
    } else {
        s128 lo;
        /* matching device: insert the zero into the Y lane. */
        __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(zero), "r"(v));
        /* matching device: keep the flattened vector in vf2 and scale it in place. */
        register v4sf flat asm("vf2") = (v4sf)__builtin_mips5900_pcpyld(hi, (v2di)lo);
        v4sf d = __builtin_mips5900_vmul(15, flat, flat, flat);
        d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
        d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
        flat = __builtin_mips5900_vmulf(15, flat, inv, flat);
        dir = (s128)flat;
    }
    func_003559C8(self, dir, func_0057F63C, argf0);
}

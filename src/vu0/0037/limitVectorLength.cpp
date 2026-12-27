#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

register v4sf vz asm("vf0"); /* matching device: VU0 unit vector. */

/* matching device: read lane x as float (sll x,x,0) */
static inline f32 GetX(v4sf v)
{
    f32 x;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* f in lane x of a vector register (the other lanes are not used) */
static inline v4sf FromX(f32 f)
{
    v4sf v;
    __asm__("" : "=r"(v) : "0"(f)); /* matching device: f moves to a VU register through a GPR (mfc1 then qmtc2) */
    return v;
}

static inline bool Longer(v4sf d, f32 max)
{
    return max * max < GetX(d);
}

/* Shortens a vector to the given length if it is longer; keeps the push on fragments small. */
extern "C" void limitVectorLength(v4sf *v, f32 max)
{
    register v4sf a asm("vf3") = *v; /* matching device: register pin */
    /* matching device: carry the length and normalized vector in vf2. */
    register v4sf d asm("vf2") = __builtin_mips5900_vmul(15, a, a, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    if (Longer(d, max)) {
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
        v4sf r;
        d = __builtin_mips5900_vmulf(15, a, inv, d);
        /* matching device: reuse the input vector register for the scale. */
        register v4sf scale asm("vf3") = FromX(max);
        __asm__("vmulx.xyzw %0,%1,%2x" : "=&j"(r) : "j"(d), "j"(scale));
        *v = r;
    }
}

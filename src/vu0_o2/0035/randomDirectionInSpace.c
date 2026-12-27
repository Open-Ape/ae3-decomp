#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: bind the VU constant register */
register v4sf vz asm("vf0");

static inline v4sf Normalize(v4sf v)
{
    v4sf l;
    l = __builtin_mips5900_vmul(15, v, v, l);
    l = __builtin_mips5900_vaddbc(11, l, l, 2, l);
    l = __builtin_mips5900_vaddbc(15, l, l, 4, l);
    return __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, l, 1)), v);
}

extern v4sf D_00697D30;

/* Returns a random direction of length 1 from the random numbers of the vector unit. */
v4sf randomDirectionInSpace(void)
{
    /* matching device: use the VU random number register */
    register f32 R asm("R");
    /* matching device: keep the vector and the seed in distinct registers */
    register v4sf r asm("vf2");
    register v4sf state asm("vf3");
    v4sf saved[1];
    for (;;) {
        /* matching device: vrinit via inline asm avoids an EE GCC reload error */
        __asm__ volatile("vrinit R,%0x" : : "j"(D_00697D30));
        r = __builtin_mips5900_vrnext(1, R, r);
        r = __builtin_mips5900_vrnext(1, R, r);
        r = __builtin_mips5900_vrnext(1, R, r);
        r = __builtin_mips5900_vrnext(2, R, r);
        r = __builtin_mips5900_vrnext(2, R, r);
        r = __builtin_mips5900_vrnext(2, R, r);
        r = __builtin_mips5900_vrnext(4, R, r);
        r = __builtin_mips5900_vrnext(4, R, r);
        r = __builtin_mips5900_vrnext(4, R, r);
        /* The original reads the W lane of r before it is set; subtracting it from itself clears it. */
        r = __builtin_mips5900_vsub(8, r, r, r);
        /* matching device: read the seed after clearing w */
        __asm__ volatile("vrget.x %0,R" : "=j"(state) : "j"(r));
        break;
    }
    /* matching device: keep this store at the field update. */
    *(volatile __typeof__(D_00697D30) *)&(D_00697D30) = state;
    saved[0] = state;
    r = __builtin_mips5900_vaddf(7, r, -1.5f, r);
    return Normalize(r);
}

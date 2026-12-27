#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
extern v4sf D_00697D30;
/* matching device: use the VU constant and random registers. */
register v4sf unit asm("vf0");

/* Returns a random direction of length 1 along the ground, y is 0. */
v4sf randomHorizontalDirection(void) {
    /* matching device: reserve the unused quadword slots in the local frame. */
    u128 reserved[1];

    /* matching device: bind the random state to the EE VU register. */
    register f32 R asm("R");
    v4sf v, length, seed;
    /* matching device: initialize the fixed random register. */
    asm volatile("vrinit R,%0x" : : "j"(D_00697D30));
    /* matching device: group the random draws before loading the float constant. */
    for (;;) {
        v = __builtin_mips5900_vrnext(1, R, v);
        v = __builtin_mips5900_vrnext(1, R, v);
        v = __builtin_mips5900_vrnext(1, R, v);
        v = __builtin_mips5900_vrnext(4, R, v);
        v = __builtin_mips5900_vrnext(4, R, v);
        v = __builtin_mips5900_vrnext(4, R, v);
        break;
    }
    v = __builtin_mips5900_vaddf(5, v, -1.5f, v);
    v = __builtin_mips5900_vsub(10, unit, unit, v);
    length = __builtin_mips5900_vmul(5, v, v, length);
    length = __builtin_mips5900_vaddbc(1, length, length, 4, length);
    v = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, length, 1)), v);
    /* matching device: read X from the random register. */
    asm volatile("vrget.x %0,R" : "=j"(seed));
    D_00697D30 = seed;
    return v;
}

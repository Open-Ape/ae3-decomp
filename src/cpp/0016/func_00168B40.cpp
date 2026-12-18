#include "common.h"

extern "C" {
extern f32 D_0063D760, D_0063D764, D_0063D768;
extern f32 D_00635488;
f32 func_001687DC(f32);
void func_00168D1C(f32);
}

extern "C" void func_00168B40(void)
{
    f32 t = D_0063D760;
    if (t != 0.0f) {
        f32 k = D_00635488;
        /* matching device: begin the divisor address in t7 after the step load. */
        register unsigned int hi asm("t7");
        asm("lui %0,%%hi(D_0063D764)" : "=r"(hi) : "f"(k));
        f32 d = t - k;
        f32 den;
        /* matching device: finish the relocated load after the subtraction. */
        asm("lwc1 %0,%%lo(D_0063D764)(%1)" : "=f"(den) : "r"(hi) : "memory");
        d = d >? 0.0f;
        D_0063D760 = d;
        func_00168D1C(D_0063D768 * func_001687DC(d / den));
    }
}

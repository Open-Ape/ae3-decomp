#include "common.h"

/* The sound object and fade parameters are inferred from the final call. */
struct Snd_001688B0 {
    u8 pad0[0x30];
    void *unk30;
};

extern "C" f32 D_0063D738;
extern "C" f32 D_0063D73C;
extern "C" f32 D_0063D740;
extern "C" f32 D_0063D744;
extern "C" s32 D_0063D748;
extern "C" f32 D_00635488;
extern "C" Snd_001688B0 *D_00649434;
extern "C" f32 func_001687DC(f32);
extern "C" void func_00274460(void *, s32, s32, f32);

extern "C" void func_001688B0(void)
{
    f32 t = D_0063D738;
    if (t != 0.0f) {
        f32 k = D_00635488;
        /* matching device: begin the divisor address in t7 after the step load. */
        register unsigned int hi asm("t7");
        asm("lui %0,%%hi(D_0063D73C)" : "=r"(hi) : "f"(k));
        f32 d = t - k;
        f32 den;
        /* matching device: finish the relocated load after the subtraction. */
        asm("lwc1 %0,%%lo(D_0063D73C)(%1)" : "=f"(den) : "r"(hi) : "memory");
        d = d >? 0.0f;
        D_0063D738 = d;
        f32 r = func_001687DC(d / den);
        f32 gain = D_0063D740 * r;
        /* matching device: keep the scaled value in f1 for the integer conversion. */
        register f32 scaled asm("$f1") = (1.0f - gain) * 128.0f;
        s32 amount = (s32)scaled;
        amount = 128 - amount;

        func_00274460(D_00649434->unk30, amount, D_0063D748, D_0063D744);
    }
}

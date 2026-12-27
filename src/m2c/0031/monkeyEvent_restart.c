#include "common.h"
#include "m2c_macros.h"

extern u8 gameRandom[];
f32 Random_float(void *, f32, f32);

void monkeyEvent_restart(u8 *self, u8 flag)
{
    /* The pointer and flag roles are inferred from the loads and final byte store. */
    f32 zero = 0.0f;
    if (*(f32 *)(self + 16) >= zero) {
        u8 *owner = *(u8 **)self;
        *(f32 *)(self + 16) = Random_float(gameRandom, *(f32 *)(owner + 100), *(f32 *)(owner + 96));
        /* matching device: keep this value in the specified register. */
        register f32 compare asm("$f2") = zero;
        /* matching device: keep this value in the specified register. */
        register f32 value asm("$f1") = zero;
        f32 *offset = (f32 *)(self + 20);
        u8 *active = self + 24;
        int on = 0;
        /* matching device: form the offset before initializing the result. */
        asm("" : "+r"(on) : "r"(offset));

        if (!flag)
            value = *(f32 *)(*(u8 **)self + 124);
        /* matching device: constrain scheduling or register allocation. */
        __asm__("" : : "r"(offset), "r"(active));
        *offset = value;
        if (self[24] && *(f32 *)(self + 16) == compare && *(f32 *)(self + 20) == compare)
            on = 1;
        *active = on;
    }
}

#include "common.h"
#include "m2c_macros.h"

void *func_00344D90(void *);
f32 func_00344DC4(void *);
s32 func_00344E14(u8 *);
s32 func_00351218(void *);
f32 func_0036DA14(f32);
extern const s32 D_0070B840[2];

s32 func_0058B7F4(void *self)
{
    u8 *owner = M2C_FIELD(self, u8 **, 0x20);
    f32 frame = func_00344DC4(owner);

    if (frame >= 16.0f) {
        void *object = M2C_FIELD(func_00344D90(owner), void **, 8);
        void *target = M2C_FIELD(object, void **, 0x148);
        M2C_FIELD(target, f32 *, 0x34) = 1.0f;
    }

    /* matching device: finish the conditional write before testing the frame range. */
    __asm__ volatile("" ::: "memory");
    if (frame >= 0.0f && frame <= 18.0f) {
        f32 wave = func_0036DA14((frame / 18.0f) * 6.2831855f);
        M2C_FIELD(self, f32 *, 0x60) = (f32)M2C_FIELD(self, s32 *, 0x58) * wave * 7.0f;
    } else {
        M2C_FIELD(self, f32 *, 0x60) = 0.0f;
    }

    if (func_00344E14(owner)) {
        /* matching device: hold the pair address in t5 and reserve t7 for the first word. */
        register const s32 *pair asm("t5") = D_0070B840;
        s32 first = D_0070B840[0];
        __asm__("" : "+r"(pair) : : "t7");

        /* matching device: load the second word in t6 while the first is live. */
        register s32 second asm("t6") = pair[1];
        __asm__("" : "+r"(second) : "r"(first));
        M2C_FIELD(self, s32 *, 0x30) = first;
        M2C_FIELD(self, s32 *, 0x34) = second;
        return func_00351218(self);
    }
    return 0;
}

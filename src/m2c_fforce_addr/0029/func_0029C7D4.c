/* matching device: folder options -Os -G0 -fforce-addr */
#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"
void func_00276234();
void func_00276538();
M2C_UNK func_002767F4();
s32 func_00276B68(void *, void *, s32, s32, f32);
f32 func_002773D4(void *, s32, s32);

void func_0029C7D4(void *arg0, void *arg1, u8 arg2) {
    s32 var_t7;

    func_00276234(arg1, arg0 + 0x40);
    M2C_FIELD(arg1, s128 *, 0x80) = (s128) M2C_FIELD(arg0, s128 *, 0x50);
    func_00276538(arg1, M2C_FIELD(arg0, s128 *, 0x60));
    /* matching device: preserve the neighboring load and store order. */
    __asm__ volatile("" ::: "memory");
    if (arg2) {
        {
            /* matching device: stage the value before releasing t6. */
            register __typeof__(var_t7) staged asm("t6") = 0 & 0xFF;
            __asm__("" : "+r"(staged));
            var_t7 = staged;
        }
        if (EQ128_ZERO((s128) M2C_FIELD(arg0, s128 *, 0x80)) != 0) {
            var_t7 = (EQ128_ZERO((s128) M2C_FIELD(arg0, s128 *, 0x90)) != 0) & 0xFF;
        }
        if ((u8)var_t7 == 0) {
            if (func_00276B68(arg1, arg0 + 0x80, 0, 0, 0.0f) != 0) {
                func_002767F4(arg1);
            }
            func_002773D4(arg1, 0, 0);
        }
    }
}

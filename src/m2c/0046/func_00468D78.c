#include "common.h"
#include "m2c_macros.h"
s32 func_001058DC();
s32 func_001082F4();
extern M2C_UNK D_006BDEA8;

s32 func_00468D78(void *arg0) {

    s32 temp_v0;
    /* matching device: preserve the chosen index in the return temporary. */
    register s32 var_t7 asm("t7");

    if (func_001082F4() == 0) {
        if (M2C_FIELD(arg0, f32 *, 0x148) >= 150.0f) {
            M2C_FIELD(arg0, f32 *, 0x148) = 0.0f;
            var_t7 = 0x10;
        } else {
            s32 choices[5] = {7, 7, 8, 9, 10};
            do {
                temp_v0 = choices[func_001058DC(&D_006BDEA8)];
            } while (temp_v0 == M2C_FIELD(arg0, s32 *, 0x58));
            /* matching device: keep the surrounding instructions in order. */
            __asm__ volatile("" ::: "memory");
            var_t7 = temp_v0;
        }
    } else {
        var_t7 = 0;
    }
    /* matching device: keep the selected result in t7. */
    __asm__("" : "+r"(var_t7));
    return var_t7;
}

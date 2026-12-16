/* matching device: folder options -Os -G0 -fno-schedule-insns */
#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"
void func_00246088();
s32 *func_00268A50();

s32 func_004FE0A0(void *arg0, void *arg1, s32 arg2) {
    /* matching device: keep var_s1 in s1 across its uses. */
    register s32 var_s1 asm("s1");
    s32 var_t7;
    /* matching device: keep the zero count in the return register until the null test. */
    register s32 var_v0 asm("v0");
    /* matching device: pin temp_t7 to its original register. */
    register void *temp_t7 asm("t7");
    void *var_s0;

    temp_t7 = M2C_FIELD(arg0, void **, 0x10);
    /* matching device: keep temp_t7 live here. */
    __asm__ volatile("" : : "r"(temp_t7));
    var_v0 = 0;
    if (temp_t7 != NULL) {
        {
            /* matching device: stage the value before releasing s0. */
            register __typeof__(var_s0) staged asm("s0") = temp_t7;
            __asm__("" : "+r"(staged));
            var_s0 = staged;
        }
        /* matching device: copy the initial count to the saved register here. */
        __asm__("" : "+r"(var_v0));
        var_s1 = var_v0;
        __asm__("" : "+r"(var_s1));
        do {
            var_t7 = 0 & 0xFF;
            if (EQ128((s128) M2C_FIELD(var_s0, s128 *, 0x20), (s128) M2C_FIELD(arg1, s128 *, 0)) != 0) {
                var_t7 = (EQ128((s128) M2C_FIELD(var_s0, s128 *, 0x30), (s128) M2C_FIELD(arg1, s128 *, 0x10)) != 0) & 0xFF;
            }
            if ((u8)var_t7 != 0) {
                var_s1 += 1;
                func_00246088(func_00268A50(arg2), M2C_FIELD(var_s0, s32 *, 0x60), var_s0 + 0x40);
            }
            var_s0 = M2C_FIELD(var_s0, void **, 0x64);
        } while (var_s0 != NULL);
        var_v0 = var_s1;
    }
    return var_v0;
}

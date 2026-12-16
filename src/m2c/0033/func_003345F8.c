#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
s32 func_00343800();
f32 func_0034522C();
M2C_UNK func_00598DF4();

void *func_003345F8(void *arg0) {
    s32 var_t7;
    void *temp_v0;
    /* matching device: keep var_s0 in s0 across its uses. */
    register void *var_s0 asm("s0");
    void *var_s1;

    var_s0 = NULL;
    __asm__("" : "+r"(var_s0));
    var_s1 = M2C_FIELD(arg0, void **, 0x20);
    if (M2C_FIELD(var_s1, u8 *, 0x850) == 0) {
        if (func_00343800(var_s1) != 0) {
            var_t7 = M2C_FIELD(M2C_FIELD(var_s1, void **, 0x41C), s32 *, 0xD8) >= 3;
        } else {
            var_t7 = 1;
            if (!(func_0034522C(var_s1) > 0.7f)) {
                var_t7 = 0;
            }
        }
        if (var_t7 != 0) {
            temp_v0 = _Znwj(0x80);
            var_s0 = temp_v0;
            func_00598DF4(temp_v0, var_s1);
        }
    }
    return var_s0;
}

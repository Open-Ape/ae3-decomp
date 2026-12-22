#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
extern M2C_UNK D_00698238;

/* BODY */
void func_0036EA6C(void) {
    s32 var_a0;
    s32 var_s1;
    s32 var_s0;
    void *temp_t6;

    var_s1 = DIntr();
    for (var_s0 = 0; var_s0 < 0x40; var_s0++) {
        temp_t6 = (u8 *)&D_00698238 + var_s0 * 0x30;
        if (M2C_FIELD(temp_t6, s32 *, 0) != 0) {
            while ((var_a0 = M2C_FIELD(temp_t6, s32 *, 4)) != 0) {
                func_0036E8B8(var_a0 + 0x80);
            }
        }
    }
    if (var_s1 != 0) {
        func_0043FBF0();
    }
}

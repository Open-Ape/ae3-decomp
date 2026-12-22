#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                /* extern */
M2C_UNK func_0043FBF0();                         /* extern */
extern M2C_UNK **D_00744DB4;

s32 func_0036EC30(void) {
    M2C_UNK *temp_t6;
    M2C_UNK *var_t4;
    s32 temp_v0;
    s32 var_v0;
    u32 temp_t6_2;
    u32 var_s0;

    var_s0 = 0;
    temp_v0 = DIntr();
    temp_t6 = *D_00744DB4;
    if (temp_t6 != D_00744DB4) {
        var_t4 = temp_t6;
        do {
            temp_t6_2 = M2C_FIELD(var_t4, u32 *, 8);
            var_t4 = M2C_FIELD(var_t4, M2C_UNK **, 0);
            var_s0 = (var_s0 < temp_t6_2) ? temp_t6_2 : var_s0;
        } while (var_t4 != D_00744DB4);
    }
    if (temp_v0 != 0) {
        func_0043FBF0();
    }
    var_v0 = 0;
    if (var_s0 != 0) {
        var_v0 = (var_s0 << 7) - 0x80;
    }
    return var_v0;
}

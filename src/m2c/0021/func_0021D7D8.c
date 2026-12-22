#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0021B384();                         /* extern */
M2C_UNK func_0036EDE8();                         /* extern */
M2C_UNK func_0041A3B0();                      /* extern */

void func_0021D7D8(void *arg0) {
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 var_s1;
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0);
    if (temp_a0 != NULL) {
        func_0041A3B0(temp_a0);
        M2C_FIELD(arg0, void **, 0) = NULL;
    }
    if (M2C_FIELD(arg0, s32 *, 4) != 0) {
        var_s1 = 0;
        if (M2C_FIELD(arg0, s32 *, 0x14) > 0) {
            do {
                temp_a0_2 = M2C_FIELD(arg0, s32 *, 4) + (var_s1 * 0x70);
                var_s1 += 1;
                func_0021B384(temp_a0_2);
            } while (var_s1 < M2C_FIELD(arg0, s32 *, 0x14));
        }
        func_0036EDE8(M2C_FIELD(arg0, s32 *, 4));
        M2C_FIELD(arg0, s32 *, 4) = 0;
    }
    temp_a0_3 = M2C_FIELD(arg0, s32 *, 0x10);
    if (temp_a0_3 != 0) {
        func_0036EDE8(temp_a0_3);
        M2C_FIELD(arg0, s32 *, 0x10) = 0;
        M2C_FIELD(arg0, s32 *, 0xC) = -1;
    }
}

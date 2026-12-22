#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002535D0();                   /* extern */
M2C_UNK func_0036EDE8();                         /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
void func_00269734();                  /* static */

void func_002696A0(M2C_UNK **arg0) {
    M2C_UNK *temp_s0;
    M2C_UNK *temp_s0_2;
    M2C_UNK *temp_s1;

    temp_s1 = *arg0;
    if (temp_s1 != NULL) {
        func_0036EDE8(M2C_FIELD(temp_s1, s32 *, 0x3C));
        temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x24);
        if (temp_s0 != NULL) {
            func_002535D0(temp_s0);
            func_0041A3B0(temp_s0);
        }
        temp_s0_2 = M2C_FIELD(temp_s1, M2C_UNK **, 0x28);
        if (temp_s0_2 != NULL) {
            func_00269734(temp_s0_2);
            func_0041A3B0(temp_s0_2);
        }
        func_0036EDE8(M2C_FIELD(temp_s1, s32 *, 0x2C));
        func_0036EDE8(M2C_FIELD(temp_s1, s32 *, 0x30));
        func_0041A3B0(temp_s1);
    }
}

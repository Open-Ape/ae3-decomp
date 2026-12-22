#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3D8(s32);                         /* extern */

void func_00183574(void *arg0) {
    s32 temp_t7;
    s32 temp_t7_2;
    s32 temp_t7_3;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x18);
    if (temp_t7 != 0) {
        func_0041A3D8(temp_t7);
    }
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x10);
    if (temp_t7_2 != 0) {
        func_0041A3D8(temp_t7_2);
    }
    temp_t7_3 = M2C_FIELD(arg0, s32 *, 0x1C);
    if (temp_t7_3 != 0) {
        func_0041A3D8(temp_t7_3);
    }
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036EDE8(s32);                         /* extern */
M2C_UNK func_0043DF08(s32);                         /* extern */

void func_005B8DC4(void *arg0) {
    s32 temp_t7;
    s32 temp_t7_2;
    s32 temp_t7_3;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x10);
    if (temp_t7 != 0) {
        func_0043DF08(temp_t7);
    }
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_t7_2 != 0) {
        func_0036EDE8(temp_t7_2);
    }
    temp_t7_3 = M2C_FIELD(arg0, s32 *, 0x14);
    if (temp_t7_3 != 0) {
        func_0043DF08(temp_t7_3);
    }
}

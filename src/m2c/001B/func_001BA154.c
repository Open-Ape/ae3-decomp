#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00278014(s32);                         /* extern */

void func_001BA154(void *arg0) {
    s32 temp_t7;
    s32 temp_t7_2;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0);
    if (temp_t7 != 0) {
        func_00278014(temp_t7);
    }
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_t7_2 != 0) {
        func_00278014(temp_t7_2);
    }
}

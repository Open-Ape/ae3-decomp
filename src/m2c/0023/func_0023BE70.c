#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3D8(s32);                         /* extern */

void func_0023BE70(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x124);
    if (temp_t7 != 0) {
        func_0041A3D8(temp_t7);
    }
    M2C_FIELD(arg0, s32 *, 0x124) = 0;
}

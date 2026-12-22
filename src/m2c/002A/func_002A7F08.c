#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038C18C(s32);                         /* extern */
M2C_UNK func_0041A3B0(s32);                         /* extern */

void func_002A7F08(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x208);
    if (temp_s0 != 0) {
        func_0038C18C(temp_s0);
        func_0041A3B0(temp_s0);
    }
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00288530(M2C_UNK);                     /* extern */
M2C_UNK func_0038D4FC(s32);                         /* extern */
M2C_UNK func_0041A3B0(s32);                         /* extern */

void func_002A9E1C(void *arg0) {
    s32 temp_s0;
    s32 temp_s0_2;

    func_0038D4FC(M2C_FIELD(arg0, s32 *, 0x40));
    temp_s0 = M2C_FIELD(arg0, s32 *, 0x40);
    if (temp_s0 != 0) {
        func_0038D4FC(temp_s0);
        func_0041A3B0(temp_s0);
    }
    func_0038D4FC(M2C_FIELD(arg0, s32 *, 0x58));
    temp_s0_2 = M2C_FIELD(arg0, s32 *, 0x58);
    if (temp_s0_2 != 0) {
        func_0038D4FC(temp_s0_2);
        func_0041A3B0(temp_s0_2);
    }
    func_00288530(0xA);
}

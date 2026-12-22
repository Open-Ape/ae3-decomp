#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00288530(M2C_UNK);                     /* extern */
M2C_UNK func_0038D4FC(s32);                         /* extern */
M2C_UNK func_0041A3B0(s32);                         /* extern */

void func_002B68E4(s32 *arg0) {
    s32 temp_s0;

    func_0038D4FC(*arg0);
    temp_s0 = *arg0;
    if (temp_s0 != 0) {
        func_0038D4FC(temp_s0);
        func_0041A3B0(temp_s0);
    }
    func_00288530(9);
}

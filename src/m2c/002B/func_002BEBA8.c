#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035E474();                         /* extern */
M2C_UNK func_0038D4FC();                   /* extern */
M2C_UNK func_0041A3B0();                   /* extern */

void func_002BEBA8(M2C_UNK *arg0) {
    M2C_UNK *temp_s0;
    M2C_UNK *temp_t7;
    s32 temp_t6;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK **, 0x70);
    if (temp_t7 != NULL) {
        func_0038D4FC(temp_t7);
        temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 0x70);
        if (temp_s0 != NULL) {
            func_0038D4FC(temp_s0);
            func_0041A3B0(temp_s0);
        }
    }
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x6C);
    if (temp_t6 != -1) {
        func_0035E474(temp_t6);
    }
    func_00288530(0x10);
    func_0041A3B0(arg0);
}

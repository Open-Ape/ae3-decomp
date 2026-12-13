#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00168838(f32, f32);                    /* extern */
M2C_UNK func_002B3DF0(s32, M2C_UNK);                /* extern */
M2C_UNK func_003215E8();                            /* extern */
s32 func_004F05E8(M2C_UNK);                         /* extern */

void func_00320E4C(void) {
    func_002B3DF0(func_004F05E8(0), 3);
    func_00168838(0.15f, 0.5f);
    func_003215E8();
}

#include "common.h"
#include "m2c_macros.h"

s32 func_0017C39C(s32, s32);                        /* extern */
M2C_UNK func_0020B3F4(s32, s32);                    /* extern */
s32 func_00221644();                                /* extern */

void func_004A17C0(void *arg0) {
    s32 temp_s0;

    if (func_0017C39C(M2C_FIELD(arg0, s32 *, 8), 7) == 0) {
        return;
    }
    temp_s0 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 8);
    func_0020B3F4(temp_s0 + 0x168, func_00221644());
}

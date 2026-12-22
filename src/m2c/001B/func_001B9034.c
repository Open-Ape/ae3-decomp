#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001B9144(void *, M2C_UNK);             /* extern */
M2C_UNK func_002782E0(s32);                         /* extern */

s32 func_001B9034(void *arg0) {
    void **temp_a0;

    temp_a0 = M2C_FIELD(arg0, void ***, 0x3C4);
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x40)(temp_a0, arg0 + 0x3C4);
    func_002782E0(M2C_FIELD(arg0, s32 *, 0x10));
    func_001B9144(arg0, 0);
    return 0;
}

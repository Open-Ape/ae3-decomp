#include "common.h"
#include "m2c_macros.h"

M2C_UNK _clearOnce(void *);                         /* extern */

s32 func_00408F20(void *arg0, u32 arg1) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x40);
    if (arg1 >= 2U) {
        return -1;
    }
    M2C_FIELD(temp_a0, u32 *, 0x87C) = arg1;
    _clearOnce(temp_a0);
    return 1;
}

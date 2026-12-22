#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00278014(s32);                         /* extern */

s32 func_001B9E68(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_t7 != 0) {
        func_00278014(temp_t7);
    }
    return 0;
}

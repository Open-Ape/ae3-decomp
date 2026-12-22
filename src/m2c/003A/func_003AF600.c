#include "common.h"
#include "m2c_macros.h"

void *func_003B3CE0();                      /* extern */
M2C_UNK memcpy();            /* extern */

s32 func_003AF600(void *arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    M2C_FIELD(arg0, s32 *, 0x30) = arg1;
    if (arg1 != 0) {
        temp_v0 = func_003B3CE0(M2C_FIELD(arg0, s32 *, 0x38), arg1 * 3);
        memcpy(temp_v0, arg2, arg1 * 0x30);
        M2C_FIELD(arg0, void **, 0x34) = temp_v0;
    } else {
        M2C_FIELD(arg0, void **, 0x34) = NULL;
    }
    return 0;
}

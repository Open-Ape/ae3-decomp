#include "common.h"
#include "m2c_macros.h"

s32 func_00362998();                                /* extern */
s32 func_003629A4();                                /* extern */
M2C_UNK memcpy(s32, s32, M2C_UNK);           /* extern */

void func_00362944(s32 arg0, s32 arg1) {
    memcpy(func_003629A4(), arg0, 0x1000);
#ifdef VERSION_SCPS_15096
    memcpy(func_00362998(), arg1, 0x10000);
#else
    memcpy(func_00362998(), arg1, 0x299B);
#endif
}

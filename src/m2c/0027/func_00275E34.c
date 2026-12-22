#include "common.h"
#include "m2c_macros.h"

s32 func_002689F8(s32);                             /* extern */
void *func_00285D64(s32, s32);                    /* extern */

void *func_00275E34(void *arg0, s32 arg1) {
    return func_00285D64(func_002689F8(M2C_FIELD(arg0, s32 *, 0x1C)), arg1);
}

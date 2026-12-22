#include "common.h"
#include "m2c_macros.h"

void *func_004E3DEC(s32, s128);                         /* extern */

void *func_0021F8B8(void *arg0, s128 position) {
    return func_004E3DEC(M2C_FIELD(arg0, s32 *, 4), position);
}

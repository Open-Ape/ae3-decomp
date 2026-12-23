#include "common.h"
#include "m2c_macros.h"

s32 func_0037A8AC(s32);

void LimitCameraEntity_onTouch(void *arg0, s32 arg1) {
    if (func_0037A8AC(arg1) != 0) {
        M2C_FIELD(arg0, s32 *, 0x120) = 0;
    }
}

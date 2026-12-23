#include "common.h"
#include "m2c_macros.h"

void **getPlayer();

void SubCameraEntity_onTouch(void *arg0, s32 arg1) {
    if (arg1 == getPlayer()) {
        M2C_FIELD(arg0, s8 *, 0x5D) = 1;
    }
}

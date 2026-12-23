#include "common.h"
#include "m2c_macros.h"

void ReviveExEntity_update(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0xA4) = (s32) (M2C_FIELD(arg0, s32 *, 0xA4) + 1);
}

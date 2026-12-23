#include "common.h"
#include "m2c_macros.h"

void Liq_update(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 1);
}

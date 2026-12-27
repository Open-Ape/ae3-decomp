#include "common.h"
#include "m2c_macros.h"

s32 monkey_KnockProcess_onHit(void *arg0) {
    return (M2C_FIELD(arg0, u8 *, 0x24) != 0) ? 0 : 3;
}

#include "common.h"
#include "m2c_macros.h"

s32 DebugEntity_onHit(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x185) = 1;
    return 1;
}

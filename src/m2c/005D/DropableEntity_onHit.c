#include "common.h"
#include "m2c_macros.h"

s32 DropableEntity_onHit(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x3C5) = 1;
    return 1;
}

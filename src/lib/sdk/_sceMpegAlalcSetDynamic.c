#include "common.h"
#include "m2c_macros.h"

void _sceMpegAlalcSetDynamic(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 8);
}

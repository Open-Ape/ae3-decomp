#include "common.h"
#include "m2c_macros.h"

s32 _sceMpegAlalcReset(void *arg0) {
    return (M2C_FIELD(arg0, s32 *, 0) + M2C_FIELD(arg0, s32 *, 4)) - M2C_FIELD(arg0, s32 *, 8);
}

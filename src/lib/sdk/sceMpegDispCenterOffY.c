#include "common.h"
#include "m2c_macros.h"

s32 sceMpegDispCenterOffY(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x40) + 0xC8;
}

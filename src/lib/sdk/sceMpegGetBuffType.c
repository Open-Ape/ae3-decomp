#include "common.h"
#include "m2c_macros.h"

s32 sceMpegGetBuffType(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x87C);
}

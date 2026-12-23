#include "common.h"
#include "m2c_macros.h"

M2C_UNK sceIpuStopDMA(s32);

s32 _sceMpegDefaultStopDMA(void *arg0) {
    sceIpuStopDMA(M2C_FIELD(arg0, s32 *, 0x40) + 0x68);
    return 1;
}

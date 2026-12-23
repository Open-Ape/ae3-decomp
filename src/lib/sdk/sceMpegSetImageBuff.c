#include "common.h"
#include "m2c_macros.h"

s32 sceMpegSetImageBuff(void *arg0, s32 arg1) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0xEC) = arg1;
    return 1;
}

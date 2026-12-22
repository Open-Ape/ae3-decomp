#include "common.h"
#include "m2c_macros.h"

s32 func_0036EDAC(s32, M2C_UNK *, M2C_UNK *);       /* extern */
extern M2C_UNK D_006EB1B0;
extern M2C_UNK D_006EB1C8;

void func_0024DCB4(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0) = func_0036EDAC(0x1400, &D_006EB1C8, &D_006EB1B0);
}

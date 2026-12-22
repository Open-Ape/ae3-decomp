#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006B1BC0;
extern M2C_UNK (*D_006B3D98)(M2C_UNK **, M2C_UNK);

void func_005A7E64(void *arg0, s128 arg1, s32 arg2) {
    M2C_FIELD(arg0, s128 *, 0x10) = arg1;
    M2C_FIELD(arg0, s32 *, 0x20) = arg2;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s8 *, 0x28) = 0;
    M2C_FIELD(arg0, s8 *, 0x29) = 0;
    M2C_FIELD(arg0, s8 *, 0x2A) = 0;
}

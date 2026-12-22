#include "common.h"
#include "m2c_macros.h"

s32 func_00402A90(void *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0x30);
    return temp_v0 + M2C_FIELD(((arg1 * 2) + temp_v0), u16 *, 2);
}

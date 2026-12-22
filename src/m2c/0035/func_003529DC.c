#include "common.h"
#include "m2c_macros.h"

s32 func_0041B8B0(s32);                             /* extern */
extern M2C_UNK D_006B3C10;

void func_003529DC(void *arg0, s32 arg1) {
    s32 temp_v0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3C10;
    temp_v0 = func_0041B8B0(arg1 * 4);
    M2C_FIELD(arg0, s32 *, 0xC) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = temp_v0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
}

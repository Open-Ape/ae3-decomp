#include "common.h"
#include "m2c_macros.h"

s32 func_0036EDAC(s32, M2C_UNK *, M2C_UNK *);       /* extern */
M2C_UNK func_0051DDD0(s32, s32, s32, M2C_UNK);      /* extern */
extern M2C_UNK D_006EDCE8;
extern M2C_UNK D_006EDD90;

s32 func_0051DBD8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_v0;

    temp_v0 = func_0036EDAC(arg1 * 0x50, &D_006EDCE8, &D_006EDD90);
    func_0051DDD0(arg2, arg3, temp_v0, 0);
    return temp_v0;
}

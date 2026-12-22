#include "common.h"
#include "m2c_macros.h"

s32 func_0036EDAC(s32, M2C_UNK *, M2C_UNK *);       /* extern */
s32 func_0051DE2C(s32 arg0, s32 arg1, s32 arg2, M2C_UNK); /* static */
extern M2C_UNK D_006EDCE8;
extern M2C_UNK D_006EDE28;

s32 func_0051DC44(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_v0;

    temp_v0 = func_0036EDAC(arg1 << 7, &D_006EDCE8, &D_006EDE28);
    func_0051DE2C(arg2, arg3, temp_v0, 0);
    return temp_v0;
}

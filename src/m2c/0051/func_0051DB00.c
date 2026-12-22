#include "common.h"
#include "m2c_macros.h"

s32 func_0036EDAC(s32, M2C_UNK *, M2C_UNK *);       /* extern */
s32 func_0051DD10(s32 arg0, s32 arg1, s32 arg2, M2C_UNK); /* static */
extern M2C_UNK D_006EDCE8;
extern M2C_UNK D_006EDD40;

s32 func_0051DB00(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_v0;

    temp_v0 = func_0036EDAC(arg1 * 0x60, &D_006EDCE8, &D_006EDD40);
    func_0051DD10(arg2, arg3, temp_v0, 0);
    return temp_v0;
}

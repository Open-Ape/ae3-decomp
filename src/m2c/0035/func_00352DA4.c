#include "common.h"
#include "m2c_macros.h"

s32 func_0036F508(void *, M2C_UNK, M2C_UNK);
extern M2C_UNK D_00698E48;

s32 func_00352DA4(void *arg0, s32 mode)
{
    s32 count = M2C_FIELD(arg0, s32 *, 8);
    if (count == 0) {
        return 0;
    }
    if (mode == 0) {
        return *M2C_FIELD(arg0, s32 **, 4);
    }
    if (mode == 1) {
        s32 index = func_0036F508(&D_00698E48, 0, count);
        return M2C_FIELD(arg0, s32 **, 4)[index];
    }
    return 0;
}

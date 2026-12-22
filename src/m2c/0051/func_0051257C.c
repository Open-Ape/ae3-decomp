#include "common.h"
#include "m2c_macros.h"

void *func_0036EDAC(s32, M2C_UNK *, M2C_UNK *);     /* extern */
M2C_UNK func_0050FC88(s32, s32, void *, M2C_UNK);   /* extern */
extern M2C_UNK D_006EC5B0;
extern M2C_UNK D_006EC600;

void *func_0051257C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_v0;

    temp_v0 = func_0036EDAC(arg1 << 6, &D_006EC600, &D_006EC5B0);
    func_0050FC88(arg2, arg3, temp_v0, 0);
    return temp_v0;
}

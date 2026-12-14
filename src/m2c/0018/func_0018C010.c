#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4();
void *func_0016533C(u16 *arg0);

s32 func_0018BFA4(M2C_UNK *arg0, s32 arg1);

s32 func_0018C010(M2C_UNK *arg0, s32 arg1, s32 arg2) {
    s32 *temp_v0;
    s32 ret;

    if (func_001651E4(arg0) == 0) {
        ret = 0;
    } else {
        temp_v0 = func_0016533C((u16 *)arg0);
        temp_v0[1] = arg2;
        temp_v0[0] = 2;
        ret = func_0018BFA4(arg0, arg1);
    }
    return ret;
}

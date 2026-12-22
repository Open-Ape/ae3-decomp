#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A7308;
extern M2C_UNK *D_0072CA78;
extern s8 D_0072CBD0;

M2C_UNK **func_004A3B0C(void **arg0, s32 arg1, void **arg2) {
    M2C_FIELD(*arg2, s32 (**)(void **), 0x11C)(arg2);
    M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
    if (D_0072CBD0 == 0) {
        D_0072CA78 = &D_006A7308;
        D_0072CBD0 = 1;
    }
    return &D_0072CA78;
}

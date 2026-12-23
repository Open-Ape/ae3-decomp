#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A7298;
extern s8 D_0072CA70;
extern M2C_UNK *D_0072CB58;

M2C_UNK **func_004A3CB0(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CA70 == 0) {
        D_0072CB58 = &D_006A7298;
        D_0072CA70 = 1;
    }
    return &D_0072CB58;
}

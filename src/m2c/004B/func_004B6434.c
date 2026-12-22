#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8F20;
extern M2C_UNK *D_0072CEE0;
extern s8 D_0072D288;

M2C_UNK **func_004B6434(void) {
    if (D_0072D288 == 0) {
        D_0072CEE0 = &D_006A8F20;
        D_0072D288 = 1;
    }
    return &D_0072CEE0;
}

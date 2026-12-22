#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A93D0;
extern s8 D_0072CC88;
extern M2C_UNK *D_0072CF08;

M2C_UNK **func_004B4ED4(void) {
    if (D_0072CC88 == 0) {
        D_0072CF08 = &D_006A93D0;
        D_0072CC88 = 1;
    }
    return &D_0072CF08;
}

#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9110;
extern s8 D_0072D2A8;
extern M2C_UNK *D_0072D330;

M2C_UNK **func_004B585C(void) {
    if (D_0072D2A8 == 0) {
        D_0072D330 = &D_006A9110;
        D_0072D2A8 = 1;
    }
    return &D_0072D330;
}

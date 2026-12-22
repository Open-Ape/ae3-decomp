#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8670;
extern s8 D_0072D1F0;
extern M2C_UNK *D_0072D2B0;

M2C_UNK **func_004AF940(void) {
    if (D_0072D1F0 == 0) {
        D_0072D2B0 = &D_006A8670;
        D_0072D1F0 = 1;
    }
    return &D_0072D2B0;
}

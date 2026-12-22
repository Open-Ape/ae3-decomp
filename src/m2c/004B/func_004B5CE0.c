#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9078;
extern s8 D_0072D0A8;
extern M2C_UNK *D_0072D0C8;

M2C_UNK **func_004B5CE0(void) {
    if (D_0072D0A8 == 0) {
        D_0072D0C8 = &D_006A9078;
        D_0072D0A8 = 1;
    }
    return &D_0072D0C8;
}

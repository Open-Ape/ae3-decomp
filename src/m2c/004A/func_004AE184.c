#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8740;
extern s8 D_0072CBF8;
extern M2C_UNK *D_0072D110;

M2C_UNK **func_004AE184(void) {
    if (D_0072CBF8 == 0) {
        D_0072D110 = &D_006A8740;
        D_0072CBF8 = 1;
    }
    return &D_0072D110;
}

#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A6CA0;
extern s8 D_0072CB38;
extern M2C_UNK *D_0072CB68;

M2C_UNK **func_004A11F0(void) {
    if (D_0072CB38 == 0) {
        D_0072CB68 = &D_006A6CA0;
        D_0072CB38 = 1;
    }
    return &D_0072CB68;
}

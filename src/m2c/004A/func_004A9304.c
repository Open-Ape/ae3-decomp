#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8A10;
extern s8 D_0072CAC8;
extern M2C_UNK *D_0072CE38;

M2C_UNK **func_004A9304(void) {
    if (D_0072CAC8 == 0) {
        D_0072CE38 = &D_006A8A10;
        D_0072CAC8 = 1;
    }
    return &D_0072CE38;
}

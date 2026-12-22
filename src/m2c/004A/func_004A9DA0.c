#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8990;
extern s8 D_0072C910;
extern M2C_UNK *D_0072D140;

M2C_UNK **func_004A9DA0(void) {
    if (D_0072C910 == 0) {
        D_0072D140 = &D_006A8990;
        D_0072C910 = 1;
    }
    return &D_0072D140;
}

#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A6C30;
extern s8 D_0072C960;
extern M2C_UNK *D_0072CA10;

M2C_UNK **func_004A1270(void) {
    if (D_0072C960 == 0) {
        D_0072CA10 = &D_006A6C30;
        D_0072C960 = 1;
    }
    return &D_0072CA10;
}

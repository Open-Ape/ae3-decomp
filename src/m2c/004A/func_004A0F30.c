#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A6E58;
extern s8 D_0072CAC0;
extern M2C_UNK *D_0072CBA0;

M2C_UNK **func_004A0F30(void) {
    if (D_0072CAC0 == 0) {
        D_0072CBA0 = &D_006A6E58;
        D_0072CAC0 = 1;
    }
    return &D_0072CBA0;
}

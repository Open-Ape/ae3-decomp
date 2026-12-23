#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A7500;
extern M2C_UNK *D_0072CA60;
extern s8 D_0072CBC8;

M2C_UNK **func_004A4658(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CBC8 == 0) {
        D_0072CA60 = &D_006A7500;
        D_0072CBC8 = 1;
    }
    return &D_0072CA60;
}

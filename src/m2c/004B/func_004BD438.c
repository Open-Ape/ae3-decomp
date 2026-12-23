#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8D70;
extern s8 D_0072CC30;
extern M2C_UNK *D_0072CEA0;

M2C_UNK **func_004BD438(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CC30 == 0) {
        D_0072CEA0 = &D_006A8D70;
        D_0072CC30 = 1;
    }
    return &D_0072CEA0;
}

#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9310;
extern s8 D_0072CB98;
extern M2C_UNK *D_0072CFD8;

M2C_UNK **func_004BE330(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CB98 == 0) {
        D_0072CFD8 = &D_006A9310;
        D_0072CB98 = 1;
    }
    return &D_0072CFD8;
}

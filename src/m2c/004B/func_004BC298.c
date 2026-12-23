#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A99A0;
extern M2C_UNK *D_0072CE28;
extern s8 D_0072CE98;

M2C_UNK **func_004BC298(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CE98 == 0) {
        D_0072CE28 = &D_006A99A0;
        D_0072CE98 = 1;
    }
    return &D_0072CE28;
}

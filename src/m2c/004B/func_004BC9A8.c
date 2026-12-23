#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8F58;
extern s8 D_0072CE78;
extern M2C_UNK *D_0072D1D8;

M2C_UNK **func_004BC9A8(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CE78 == 0) {
        D_0072D1D8 = &D_006A8F58;
        D_0072CE78 = 1;
    }
    return &D_0072D1D8;
}

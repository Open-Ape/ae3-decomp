#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8B30;
extern M2C_UNK *D_0072CE18;
extern s8 D_0072D1B8;

M2C_UNK **func_004B7994(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072D1B8 == 0) {
        D_0072CE18 = &D_006A8B30;
        D_0072D1B8 = 1;
    }
    return &D_0072CE18;
}

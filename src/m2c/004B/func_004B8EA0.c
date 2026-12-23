#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9AB8;
extern M2C_UNK *D_0072CE00;
extern s8 D_0072D2B8;

M2C_UNK **func_004B8EA0(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072D2B8 == 0) {
        D_0072CE00 = &D_006A9AB8;
        D_0072D2B8 = 1;
    }
    return &D_0072CE00;
}

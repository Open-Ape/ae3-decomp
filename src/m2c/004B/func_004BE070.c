#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9410;
extern M2C_UNK *D_0072CEF8;
extern s8 D_0072D368;

M2C_UNK **func_004BE070(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072D368 == 0) {
        D_0072CEF8 = &D_006A9410;
        D_0072D368 = 1;
    }
    return &D_0072CEF8;
}

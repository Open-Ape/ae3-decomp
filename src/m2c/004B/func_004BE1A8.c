#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8AF0;
extern M2C_UNK *D_0072CE30;
extern s8 D_0072CFC8;

M2C_UNK **func_004BE1A8(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CFC8 == 0) {
        D_0072CE30 = &D_006A8AF0;
        D_0072CFC8 = 1;
    }
    return &D_0072CE30;
}

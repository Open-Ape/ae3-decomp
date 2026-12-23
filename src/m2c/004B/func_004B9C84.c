#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9798;
extern s8 D_0072D028;
extern M2C_UNK *D_0072D2C0;

M2C_UNK **func_004B9C84(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072D028 == 0) {
        D_0072D2C0 = &D_006A9798;
        D_0072D028 = 1;
    }
    return &D_0072D2C0;
}

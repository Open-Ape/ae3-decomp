#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8D18;
extern s8 D_0072CC48;
extern M2C_UNK *D_0072CE58;

M2C_UNK **func_004B9F5C(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CC48 == 0) {
        D_0072CE58 = &D_006A8D18;
        D_0072CC48 = 1;
    }
    return &D_0072CE58;
}

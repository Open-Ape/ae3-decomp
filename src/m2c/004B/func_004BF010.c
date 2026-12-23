#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9008;
extern M2C_UNK *D_0072CD10;
extern s8 D_0072CEC0;

M2C_UNK **func_004BF010(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CEC0 == 0) {
        D_0072CD10 = &D_006A9008;
        D_0072CEC0 = 1;
    }
    return &D_0072CD10;
}

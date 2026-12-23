#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9CE0;
extern s8 D_0072D100;
extern M2C_UNK *D_0072D250;

M2C_UNK **func_004C1234(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072D100 == 0) {
        D_0072D250 = &D_006A9CE0;
        D_0072D100 = 1;
    }
    return &D_0072D250;
}

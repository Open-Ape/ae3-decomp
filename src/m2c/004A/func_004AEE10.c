#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A86D0;
extern M2C_UNK *D_0072CDF8;
extern s8 D_0072D308;

M2C_UNK **func_004AEE10(void) {
    if (D_0072D308 == 0) {
        D_0072CDF8 = &D_006A86D0;
        D_0072D308 = 1;
    }
    return &D_0072CDF8;
}

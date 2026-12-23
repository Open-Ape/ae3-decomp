#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9530;
extern s8 D_0072CFE8;
extern M2C_UNK *D_0072D0E0;

M2C_UNK **func_004C105C(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CFE8 == 0) {
        D_0072D0E0 = &D_006A9530;
        D_0072CFE8 = 1;
    }
    return &D_0072D0E0;
}

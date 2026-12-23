#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9A20;
extern s8 D_0072D058;
extern M2C_UNK *D_0072D1E0;

M2C_UNK **func_004BC3A4(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072D058 == 0) {
        D_0072D1E0 = &D_006A9A20;
        D_0072D058 = 1;
    }
    return &D_0072D1E0;
}

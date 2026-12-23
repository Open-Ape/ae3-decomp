#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A75E0;
extern M2C_UNK *D_0072C9A8;
extern s8 D_0072CA18;

M2C_UNK **func_004A4608(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CA18 == 0) {
        D_0072C9A8 = &D_006A75E0;
        D_0072CA18 = 1;
    }
    return &D_0072C9A8;
}

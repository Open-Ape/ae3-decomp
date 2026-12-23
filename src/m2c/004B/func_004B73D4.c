#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8CC0;
extern s8 D_0072CD48;
extern M2C_UNK *D_0072CF40;

M2C_UNK **func_004B73D4(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CD48 == 0) {
        D_0072CF40 = &D_006A8CC0;
        D_0072CD48 = 1;
    }
    return &D_0072CF40;
}

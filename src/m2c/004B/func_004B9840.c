#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9860;
extern s8 D_0072CF48;
extern M2C_UNK *D_0072CFB8;

M2C_UNK **func_004B9840(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CF48 == 0) {
        D_0072CFB8 = &D_006A9860;
        D_0072CF48 = 1;
    }
    return &D_0072CFB8;
}

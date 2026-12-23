#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9588;
extern M2C_UNK *D_0072D180;
extern s8 D_0072D248;

M2C_UNK **func_004BA9E0(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072D248 == 0) {
        D_0072D180 = &D_006A9588;
        D_0072D248 = 1;
    }
    return &D_0072D180;
}

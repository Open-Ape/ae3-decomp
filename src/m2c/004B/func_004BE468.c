#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AA6A8;
extern s8 D_0072C8D0;
extern M2C_UNK *D_0072CD30;

M2C_UNK **func_004BE468(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072C8D0 == 0) {
        D_0072CD30 = &D_006AA6A8;
        D_0072C8D0 = 1;
    }
    return &D_0072CD30;
}

#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9D28;
extern M2C_UNK *D_0072CD38;
extern s8 D_0072CFE0;

M2C_UNK **func_004BDBD8(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CFE0 == 0) {
        D_0072CD38 = &D_006A9D28;
        D_0072CFE0 = 1;
    }
    return &D_0072CD38;
}

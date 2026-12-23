#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9BA0;
extern s8 D_0072C888;
extern M2C_UNK *D_0072CF88;

M2C_UNK **func_004B866C(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072C888 == 0) {
        D_0072CF88 = &D_006A9BA0;
        D_0072C888 = 1;
    }
    return &D_0072CF88;
}

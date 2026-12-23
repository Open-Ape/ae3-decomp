#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9B48;
extern s8 D_0072C8B8;
extern M2C_UNK *D_0072CED0;

M2C_UNK **func_004C1594(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072C8B8 == 0) {
        D_0072CED0 = &D_006A9B48;
        D_0072C8B8 = 1;
    }
    return &D_0072CED0;
}

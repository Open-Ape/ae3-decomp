#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9390;
extern s8 D_0072C9E0;
extern M2C_UNK *D_0072CDD8;

M2C_UNK **func_004B82CC(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072C9E0 == 0) {
        D_0072CDD8 = &D_006A9390;
        D_0072C9E0 = 1;
    }
    return &D_0072CDD8;
}

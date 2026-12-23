#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9898;
extern M2C_UNK *D_0072CD00;
extern s8 D_0072CF18;

M2C_UNK **func_004B9478(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CF18 == 0) {
        D_0072CD00 = &D_006A9898;
        D_0072CF18 = 1;
    }
    return &D_0072CD00;
}

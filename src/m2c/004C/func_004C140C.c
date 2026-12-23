#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9C98;
extern s8 D_0072CE50;
extern M2C_UNK *D_0072CEB0;

M2C_UNK **func_004C140C(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CE50 == 0) {
        D_0072CEB0 = &D_006A9C98;
        D_0072CE50 = 1;
    }
    return &D_0072CEB0;
}

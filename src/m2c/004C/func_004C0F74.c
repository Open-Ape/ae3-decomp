#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AA700;
extern s8 D_0072CDE8;
extern M2C_UNK *D_0072CE20;

M2C_UNK **func_004C0F74(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CDE8 == 0) {
        D_0072CE20 = &D_006AA700;
        D_0072CDE8 = 1;
    }
    return &D_0072CE20;
}

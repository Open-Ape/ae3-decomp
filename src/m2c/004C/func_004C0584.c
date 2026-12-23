#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AA450;
extern s8 D_0072CF28;
extern M2C_UNK *D_0072D298;

M2C_UNK **func_004C0584(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CF28 == 0) {
        D_0072D298 = &D_006AA450;
        D_0072CF28 = 1;
    }
    return &D_0072D298;
}

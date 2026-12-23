#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AA4F0;
extern s8 D_0072D128;
extern M2C_UNK *D_0072D2D0;

M2C_UNK **func_004BEFC0(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072D128 == 0) {
        D_0072D2D0 = &D_006AA4F0;
        D_0072D128 = 1;
    }
    return &D_0072D2D0;
}

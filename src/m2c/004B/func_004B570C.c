#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A91C8;
extern s8 D_0072D118;
extern M2C_UNK *D_0072D360;

M2C_UNK **func_004B570C(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072D118 == 0) {
        D_0072D360 = &D_006A91C8;
        D_0072D118 = 1;
    }
    return &D_0072D360;
}

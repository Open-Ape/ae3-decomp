#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A92B8;
extern s8 D_0072C870;
extern M2C_UNK *D_0072D158;

M2C_UNK **func_004B550C(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072C870 == 0) {
        D_0072D158 = &D_006A92B8;
        D_0072C870 = 1;
    }
    return &D_0072D158;
}

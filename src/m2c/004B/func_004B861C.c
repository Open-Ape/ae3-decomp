#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9260;
extern s8 D_0072C820;
extern M2C_UNK *D_0072CD08;

M2C_UNK **func_004B861C(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072C820 == 0) {
        D_0072CD08 = &D_006A9260;
        D_0072C820 = 1;
    }
    return &D_0072CD08;
}

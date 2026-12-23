#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9188;
extern s8 D_0072CDC8;
extern M2C_UNK *D_0072D300;

M2C_UNK **func_004B575C(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CDC8 == 0) {
        D_0072D300 = &D_006A9188;
        D_0072CDC8 = 1;
    }
    return &D_0072D300;
}

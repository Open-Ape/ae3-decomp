#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9AF0;
extern s8 D_0072C848;
extern M2C_UNK *D_0072D258;

M2C_UNK **func_004B8894(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072C848 == 0) {
        D_0072D258 = &D_006A9AF0;
        D_0072C848 = 1;
    }
    return &D_0072D258;
}

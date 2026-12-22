#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8828;
extern M2C_UNK *D_0072D218;
extern s8 D_0072D280;

M2C_UNK **func_004AC87C(void) {
    if (D_0072D280 == 0) {
        D_0072D218 = &D_006A8828;
        D_0072D280 = 1;
    }
    return &D_0072D218;
}

#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8938;
extern M2C_UNK *D_0072D000;
extern s8 D_0072D260;

M2C_UNK **func_004AAA38(void) {
    if (D_0072D260 == 0) {
        D_0072D000 = &D_006A8938;
        D_0072D260 = 1;
    }
    return &D_0072D000;
}

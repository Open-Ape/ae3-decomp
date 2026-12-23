#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9BF8;
extern s8 D_0072C9C8;
extern M2C_UNK *D_0072D2F0;

M2C_UNK **func_004BE380(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072C9C8 == 0) {
        D_0072D2F0 = &D_006A9BF8;
        D_0072C9C8 = 1;
    }
    return &D_0072D2F0;
}

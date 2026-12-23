#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A98F0;
extern s8 D_0072D1C8;
extern M2C_UNK *D_0072D270;

M2C_UNK **func_004C0E0C(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072D1C8 == 0) {
        D_0072D270 = &D_006A98F0;
        D_0072D1C8 = 1;
    }
    return &D_0072D270;
}

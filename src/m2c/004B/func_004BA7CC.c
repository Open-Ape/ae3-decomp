#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A95E0;
extern M2C_UNK *D_0072CF90;
extern s8 D_0072D088;

M2C_UNK **func_004BA7CC(void **arg0, s32 arg1, void **arg2) {
    M2C_FIELD(*arg2, s32 (**)(void **), 0xE4)(arg2);
    M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
    if (D_0072D088 == 0) {
        D_0072CF90 = &D_006A95E0;
        D_0072D088 = 1;
    }
    return &D_0072CF90;
}

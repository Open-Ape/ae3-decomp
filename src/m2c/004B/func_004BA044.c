#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9740;
extern s8 D_0072CC10;
extern M2C_UNK *D_0072D2C8;

M2C_UNK **func_004BA044(void **arg0, s32 arg1, void **arg2) {
    M2C_FIELD(*arg2, s32 (**)(void **), 0xC4)(arg2);
    M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
    if (D_0072CC10 == 0) {
        D_0072D2C8 = &D_006A9740;
        D_0072CC10 = 1;
    }
    return &D_0072D2C8;
}

#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9490;
extern s8 D_0072D1F8;
extern M2C_UNK *D_0072D220;

M2C_UNK **func_004C136C(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072D1F8 == 0) {
        D_0072D220 = &D_006A9490;
        D_0072D1F8 = 1;
    }
    return &D_0072D220;
}

#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A94D8;
extern M2C_UNK *D_0072CD90;
extern s8 D_0072D2F8;

M2C_UNK **func_004BABB8(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072D2F8 == 0) {
        D_0072CD90 = &D_006A94D8;
        D_0072D2F8 = 1;
    }
    return &D_0072CD90;
}

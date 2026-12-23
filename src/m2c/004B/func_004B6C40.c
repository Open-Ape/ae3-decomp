#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8EC0;
extern M2C_UNK *D_0072CF30;
extern s8 D_0072D0E8;

M2C_UNK **func_004B6C40(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072D0E8 == 0) {
        D_0072CF30 = &D_006A8EC0;
        D_0072D0E8 = 1;
    }
    return &D_0072CF30;
}

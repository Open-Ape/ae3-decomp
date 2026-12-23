#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9828;
extern M2C_UNK *D_0072D0D8;
extern s8 D_0072D2A0;

M2C_UNK **func_004B9890(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072D2A0 == 0) {
        D_0072D0D8 = &D_006A9828;
        D_0072D2A0 = 1;
    }
    return &D_0072D0D8;
}

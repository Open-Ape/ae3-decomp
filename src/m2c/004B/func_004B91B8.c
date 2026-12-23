#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A99E0;
extern s8 D_0072CD80;
extern M2C_UNK *D_0072D040;

M2C_UNK **func_004B91B8(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CD80 == 0) {
        D_0072D040 = &D_006A99E0;
        D_0072CD80 = 1;
    }
    return &D_0072D040;
}

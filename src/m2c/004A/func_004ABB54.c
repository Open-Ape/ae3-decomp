#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A88B0;
extern s8 D_0072CC98;
extern M2C_UNK *D_0072D318;

M2C_UNK **func_004ABB54(void) {
    if (D_0072CC98 == 0) {
        D_0072D318 = &D_006A88B0;
        D_0072CC98 = 1;
    }
    return &D_0072D318;
}

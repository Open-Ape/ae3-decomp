#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AA498;
extern s8 D_0072D018;
extern M2C_UNK *D_0072D0B8;

M2C_UNK **func_004BFEA0(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072D018 == 0) {
        D_0072D0B8 = &D_006AA498;
        D_0072D018 = 1;
    }
    return &D_0072D0B8;
}

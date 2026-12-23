#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A8B70;
extern s8 D_0072CD58;
extern M2C_UNK *D_0072CE88;

M2C_UNK **func_004B77A0(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CD58 == 0) {
        D_0072CE88 = &D_006A8B70;
        D_0072CD58 = 1;
    }
    return &D_0072CE88;
}

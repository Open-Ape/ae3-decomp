#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9948;
extern M2C_UNK *D_0072CCF8;
extern s8 D_0072CF20;

M2C_UNK **func_004BEF70(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CF20 == 0) {
        D_0072CCF8 = &D_006A9948;
        D_0072CF20 = 1;
    }
    return &D_0072CCF8;
}

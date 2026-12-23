#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AA160;
extern s8 D_0072CCA0;
extern M2C_UNK *D_0072D0F0;

M2C_UNK **func_004C0C3C(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CCA0 == 0) {
        D_0072D0F0 = &D_006AA160;
        D_0072CCA0 = 1;
    }
    return &D_0072D0F0;
}

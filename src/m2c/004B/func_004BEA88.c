#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AA2C0;
extern s8 D_0072CCA8;
extern M2C_UNK *D_0072D338;

M2C_UNK **func_004BEA88(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CCA8 == 0) {
        D_0072D338 = &D_006AA2C0;
        D_0072CCA8 = 1;
    }
    return &D_0072D338;
}

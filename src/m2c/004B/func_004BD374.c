#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9690;
extern s8 D_0072CC58;
extern M2C_UNK *D_0072CFC0;

M2C_UNK **func_004BD374(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CC58 == 0) {
        D_0072CFC0 = &D_006A9690;
        D_0072CC58 = 1;
    }
    return &D_0072CFC0;
}

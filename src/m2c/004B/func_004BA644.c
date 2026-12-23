#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A95E0;
extern M2C_UNK *D_0072CF90;
extern s8 D_0072D088;

M2C_UNK **func_004BA644(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072D088 == 0) {
        D_0072CF90 = &D_006A95E0;
        D_0072D088 = 1;
    }
    return &D_0072CF90;
}

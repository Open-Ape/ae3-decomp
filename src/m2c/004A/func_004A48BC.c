#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A73B0;
extern M2C_UNK *D_0072C928;
extern s8 D_0072C988;

M2C_UNK **func_004A48BC(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072C988 == 0) {
        D_0072C928 = &D_006A73B0;
        D_0072C988 = 1;
    }
    return &D_0072C928;
}

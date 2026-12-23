#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A6FF8;
extern s8 D_0072CA58;
extern M2C_UNK *D_0072CBD8;

M2C_UNK **func_004A49CC(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CA58 == 0) {
        D_0072CBD8 = &D_006A6FF8;
        D_0072CA58 = 1;
    }
    return &D_0072CBD8;
}

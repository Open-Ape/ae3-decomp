#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A71B8;
extern s8 D_0072C9D8;
extern M2C_UNK *D_0072C9E8;

M2C_UNK **func_004A5120(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072C9D8 == 0) {
        D_0072C9E8 = &D_006A71B8;
        D_0072C9D8 = 1;
    }
    return &D_0072C9E8;
}

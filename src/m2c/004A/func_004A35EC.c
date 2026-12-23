#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A7378;
extern M2C_UNK *D_0072C968;
extern s8 D_0072CA08;

M2C_UNK **func_004A35EC(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CA08 == 0) {
        D_0072C968 = &D_006A7378;
        D_0072CA08 = 1;
    }
    return &D_0072C968;
}

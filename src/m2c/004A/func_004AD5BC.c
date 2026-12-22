#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A87B0;
extern s8 D_0072CF68;
extern M2C_UNK *D_0072CFD0;

M2C_UNK **func_004AD5BC(void) {
    if (D_0072CF68 == 0) {
        D_0072CFD0 = &D_006A87B0;
        D_0072CF68 = 1;
    }
    return &D_0072CFD0;
}

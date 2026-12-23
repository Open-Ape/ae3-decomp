#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AA7B0;
extern s8 D_0072C8B0;
extern M2C_UNK *D_0072D238;

M2C_UNK **func_004C1544(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072C8B0 == 0) {
        D_0072D238 = &D_006AA7B0;
        D_0072C8B0 = 1;
    }
    return &D_0072D238;
}

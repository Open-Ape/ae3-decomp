#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AA5A0;
extern s8 D_0072CCC8;
extern M2C_UNK *D_0072D1A0;

M2C_UNK **func_004C0AB4(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CCC8 == 0) {
        D_0072D1A0 = &D_006AA5A0;
        D_0072CCC8 = 1;
    }
    return &D_0072D1A0;
}

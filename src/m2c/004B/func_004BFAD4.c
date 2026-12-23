#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A9740;
extern s8 D_0072CC10;
extern M2C_UNK *D_0072D2C8;

M2C_UNK **func_004BFAD4(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
    if (D_0072CC10 == 0) {
        D_0072D2C8 = &D_006A9740;
        D_0072CC10 = 1;
    }
    return &D_0072D2C8;
}

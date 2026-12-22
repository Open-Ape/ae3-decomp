#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK);          /* extern */
extern s8 D_0072CD40;
extern M2C_UNK D_00771DF0;

M2C_UNK *func_004B2D40(void) {
    if (D_0072CD40 == 0) {
        func_0035AB88(&D_00771DF0, 0);
        D_0072CD40 = 1;
    }
    return &D_00771DF0;
}

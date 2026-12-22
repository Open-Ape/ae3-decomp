#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
extern M2C_UNK D_006D31B0;
extern s8 D_0072D1A8;
extern M2C_UNK D_00771F10;

M2C_UNK *func_004C4718(void) {
    if (D_0072D1A8 == 0) {
        func_0035AB88(&D_00771F10, &D_006D31B0);
        D_0072D1A8 = 1;
    }
    return &D_00771F10;
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
extern M2C_UNK D_006D1BF8;
extern s8 D_0072D150;
extern M2C_UNK D_00771EB0;

M2C_UNK *func_004C3F14(void) {
    if (D_0072D150 == 0) {
        func_0035AB88(&D_00771EB0, &D_006D1BF8);
        D_0072D150 = 1;
    }
    return &D_00771EB0;
}

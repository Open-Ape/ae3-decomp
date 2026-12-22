#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
extern M2C_UNK D_006D14A8;
extern s8 D_0072CE40;
extern M2C_UNK D_00771E50;

M2C_UNK *func_004C3BF8(void) {
    if (D_0072CE40 == 0) {
        func_0035AB88(&D_00771E50, &D_006D14A8);
        D_0072CE40 = 1;
    }
    return &D_00771E50;
}

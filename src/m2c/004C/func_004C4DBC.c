#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
extern M2C_UNK D_006D4780;
extern s8 D_0072CE90;
extern M2C_UNK D_00771F50;

M2C_UNK *func_004C4DBC(void) {
    if (D_0072CE90 == 0) {
        func_0035AB88(&D_00771F50, &D_006D4780);
        D_0072CE90 = 1;
    }
    return &D_00771F50;
}

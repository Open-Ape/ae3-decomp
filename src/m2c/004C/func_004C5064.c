#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
extern M2C_UNK D_006D50B0;
extern s8 D_0072CD70;
extern M2C_UNK D_00771F90;

M2C_UNK *func_004C5064(void) {
    if (D_0072CD70 == 0) {
        func_0035AB88(&D_00771F90, &D_006D50B0);
        D_0072CD70 = 1;
    }
    return &D_00771F90;
}

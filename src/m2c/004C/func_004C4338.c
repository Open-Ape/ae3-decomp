#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
extern s8 D_0072CBB0;
extern M2C_UNK D_00771EF0;

M2C_UNK *func_004C4338(void) {
    if (D_0072CBB0 == 0) {
        func_0035AB88(&D_00771EF0, NULL);
        D_0072CBB0 = 1;
    }
    return &D_00771EF0;
}

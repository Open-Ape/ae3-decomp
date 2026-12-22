#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
extern s8 D_0072CF78;
extern M2C_UNK D_00771F30;

M2C_UNK *func_004C4798(void) {
    if (D_0072CF78 == 0) {
        func_0035AB88(&D_00771F30, NULL);
        D_0072CF78 = 1;
    }
    return &D_00771F30;
}

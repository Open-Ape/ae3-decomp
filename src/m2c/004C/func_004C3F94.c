#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
extern s8 D_0072CD60;
extern M2C_UNK D_00771E90;

M2C_UNK *func_004C3F94(void) {
    if (D_0072CD60 == 0) {
        func_0035AB88(&D_00771E90, NULL);
        D_0072CD60 = 1;
    }
    return &D_00771E90;
}

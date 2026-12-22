#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK);          /* extern */
extern s8 D_0072D078;
extern M2C_UNK D_00771E10;

M2C_UNK *func_004B40E0(void) {
    if (D_0072D078 == 0) {
        func_0035AB88(&D_00771E10, 0);
        D_0072D078 = 1;
    }
    return &D_00771E10;
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
extern M2C_UNK D_006D6308;
extern s8 D_0072D348;
extern M2C_UNK D_00771FD0;

M2C_UNK *func_004C55F8(void) {
    if (D_0072D348 == 0) {
        func_0035AB88(&D_00771FD0, &D_006D6308);
        D_0072D348 = 1;
    }
    return &D_00771FD0;
}

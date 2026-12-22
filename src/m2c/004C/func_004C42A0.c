#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
extern M2C_UNK D_006D2928;
extern s8 D_0072C930;
extern M2C_UNK D_00771ED0;

M2C_UNK *func_004C42A0(void) {
    if (D_0072C930 == 0) {
        func_0035AB88(&D_00771ED0, &D_006D2928);
        D_0072C930 = 1;
    }
    return &D_00771ED0;
}

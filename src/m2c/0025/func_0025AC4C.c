#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0025B5A0(M2C_UNK *);                   /* extern */
M2C_UNK func_00428B80(M2C_UNK *);                   /* extern */
extern s8 D_0073F290;
extern M2C_UNK D_0073F2A0;
extern M2C_UNK func_0025BA74;

M2C_UNK *func_0025AC4C(void) {
    if (D_0073F290 == 0) {
        func_0025B5A0(&D_0073F2A0);
        D_0073F290 = 1;
        func_00428B80(&func_0025BA74);
    }
    return &D_0073F2A0;
}

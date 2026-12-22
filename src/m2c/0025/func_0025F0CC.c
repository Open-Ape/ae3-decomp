#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0025F04C(M2C_UNK *);                   /* extern */
extern s8 D_0073F7C8;
extern M2C_UNK D_0073F7D0;

M2C_UNK *func_0025F0CC(void) {
    if (D_0073F7C8 == 0) {
        func_0025F04C(&D_0073F7D0);
        D_0073F7C8 = 1;
    }
    return &D_0073F7D0;
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0049A688(M2C_UNK *);                   /* extern */
extern s8 D_0072C7A0;
extern M2C_UNK D_00771798;

M2C_UNK *func_0051EF34(void) {
    if (D_0072C7A0 == 0) {
        func_0049A688(&D_00771798);
        D_0072C7A0 = 1;
    }
    return &D_00771798;
}

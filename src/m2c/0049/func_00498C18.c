#include "common.h"
#include "m2c_macros.h"

M2C_UNK strcpy(M2C_UNK **, M2C_UNK *);       /* extern */
extern M2C_UNK D_006C6570;
extern M2C_UNK D_006C6578;

M2C_UNK **func_00498C18(void *arg0, M2C_UNK **arg1) {
    M2C_UNK *var_a1;

    if (*M2C_FIELD(arg0, u8 **, 8) != 0) {
        var_a1 = &D_006C6570;
    } else {
        var_a1 = &D_006C6578;
    }
    strcpy(arg1, var_a1);
    return arg1;
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800(M2C_UNK);                    /* extern */

M2C_UNK *func_0026A854(void *arg0) {
    M2C_UNK *temp_v0;

    if (M2C_FIELD(arg0, M2C_UNK **, 0x110) == NULL) {
        temp_v0 = func_0041B800(4);
        func_0026A510(temp_v0);
        M2C_FIELD(arg0, M2C_UNK **, 0x110) = temp_v0;
    }
    return M2C_FIELD(arg0, M2C_UNK **, 0x110);
}

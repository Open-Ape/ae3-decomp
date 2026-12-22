#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */
M2C_UNK func_00517494(M2C_UNK *);                   /* extern */
M2C_UNK func_005174D8(M2C_UNK *, s32, M2C_UNK);     /* extern */

void func_0026D080(M2C_UNK **arg0) {
    M2C_UNK *temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 == NULL) {
        return;
    }
    func_005174D8(M2C_FIELD(temp_s0, M2C_UNK **, 0), M2C_FIELD(temp_s0, s32 *, 4), 0);
    func_00517494(temp_s0);
    func_0041A3B0(temp_s0);
}

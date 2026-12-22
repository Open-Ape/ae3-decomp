#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003845C0();                            /* extern */
M2C_UNK *func_0041B800(M2C_UNK);                    /* extern */
extern M2C_UNK D_006B6FD8;

void func_00384B40(void *arg0) {
    M2C_UNK *temp_v0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B6FD8;
    temp_v0 = func_0041B800(0x44);
    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_v0;
    *temp_v0 = NULL;
    func_003845C0();
}

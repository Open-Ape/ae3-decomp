#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800(M2C_UNK);                    /* extern */
M2C_UNK func_00516C34(M2C_UNK *);                   /* extern */
extern M2C_UNK *D_006496F4;

void func_0026CAE0(void) {
    M2C_UNK *temp_v0;

    temp_v0 = func_0041B800(0x30);
    func_00516C34(temp_v0);
    D_006496F4 = temp_v0;
}

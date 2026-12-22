#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800(M2C_UNK);                    /* extern */
M2C_UNK func_005F771C(M2C_UNK *);                   /* extern */
extern M2C_UNK D_006B5DE0;

void func_0038168C(void *arg0) {
    M2C_UNK *temp_v0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B5DE0;
    temp_v0 = func_0041B800(0xA0);
    func_005F771C(temp_v0);
    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_v0;
}

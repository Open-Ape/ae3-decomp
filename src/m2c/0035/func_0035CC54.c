#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF33C(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_005B62E0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B3EC0;

void func_0035CC54(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3EC0;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x14);
    if (temp_s0 != NULL) {
        func_005B62E0(temp_s0);
        func_0041A3B0(temp_s0);
        M2C_FIELD(arg0, M2C_UNK ***, 0x14) = NULL;
    }
    func_001EF33C(arg0);
    func_0041A3B0(arg0);
}

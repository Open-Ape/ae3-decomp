#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378190(M2C_UNK **);                  /* extern */
M2C_UNK func_00378B88(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B62B8;

void func_005FD194(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B62B8;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x48);
    if (temp_s0 != NULL) {
        func_00378B88(temp_s0);
        func_0041A3B0(temp_s0);
    }
    func_00378190(arg0);
    func_0041A3B0(arg0);
}

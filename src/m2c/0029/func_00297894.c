#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002A7AF8(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_0052A4E0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006AFF08;

void func_00297894(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AFF08;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x140);
    if (temp_s0 != NULL) {
        func_002A7AF8(temp_s0);
        func_0041A3B0(temp_s0);
    }
    func_0052A4E0(arg0);
    func_0041A3B0(arg0);
}

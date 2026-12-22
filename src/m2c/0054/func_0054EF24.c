#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00275C90(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B07B0;

void func_0054EF24(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B07B0;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x80);
    if (temp_s0 != NULL) {
        func_00275C90(temp_s0);
        func_0041A3B0(temp_s0);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A2E98;
    func_0041A3B0(arg0);
}

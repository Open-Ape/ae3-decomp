#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001056EC();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A43F0;

void func_00111CEC(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A43F0;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x58);
    if (temp_s0 != NULL) {
        func_0010C5D0(temp_s0);
        func_0041A3B0(temp_s0);
    }
    func_001056EC();
    func_0010DA3C();
    func_0010DDA8();
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A2E98;
    func_0041A3B0(arg0);
}

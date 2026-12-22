#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
void func_004F0738(M2C_UNK **arg0);                 /* static */
extern M2C_UNK D_006A32A8;
extern M2C_UNK D_006AE640;

void func_004EFCAC(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AE640;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x40);
    if (temp_s0 != NULL) {
        func_004F0738(temp_s0);
        func_0041A3B0(temp_s0);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A32A8;
    func_0041A3B0(arg0);
}

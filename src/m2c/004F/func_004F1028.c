#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015A63C();                      /* extern */
extern M2C_UNK D_006AE6E0;
extern M2C_UNK D_006AE700;
extern M2C_UNK D_006AE728;
extern M2C_UNK D_006AE750;

void func_004F1028(void *arg0) {
    void *var_s0;

    M2C_FIELD(arg0, s8 *, 4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AE6E0;
    var_s0 = arg0;
    func_0015A63C(arg0 + 8);
    M2C_FIELD(var_s0, M2C_UNK **, 0xC) = &D_006AE750;
    M2C_FIELD(var_s0, M2C_UNK **, 0x10) = &D_006AE728;
    M2C_FIELD(var_s0, M2C_UNK **, 0x14) = &D_006AE700;
    return;
}

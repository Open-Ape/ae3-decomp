#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B3B8();                      /* extern */
M2C_UNK func_00275C90();                      /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A8A68;
extern M2C_UNK D_006B1100;

void func_00567CA8(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B1100;
    func_00275C90(arg0 + 0x110);
    func_0020B3B8(var_s0 + 0x100);
    M2C_FIELD(var_s0, M2C_UNK **, 0xC0) = &D_006A8A68;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006A2E98;
    return;
}

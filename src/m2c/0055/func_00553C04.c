#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015A63C();                      /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */
extern M2C_UNK D_006B08C8;
extern M2C_UNK D_006B08E8;
extern M2C_UNK D_006B0910;
extern M2C_UNK D_006B0938;

void func_00553C04(void *arg0) {
    void *var_s0;

    M2C_FIELD(arg0, s8 *, 4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B08C8;
    var_s0 = arg0;
    func_0015A63C(arg0 + 8);
    M2C_FIELD(var_s0, M2C_UNK **, 0xC) = &D_006B0938;
    M2C_FIELD(var_s0, M2C_UNK **, 0x10) = &D_006B0910;
    M2C_FIELD(var_s0, M2C_UNK **, 0x14) = &D_006B08E8;
    return;
}

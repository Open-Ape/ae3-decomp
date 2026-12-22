#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00165220();                      /* extern */
M2C_UNK func_00275C90();                   /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);     /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B05D8;

void func_005472B8(M2C_UNK *arg0) {
    M2C_UNK *var_s0;
    M2C_UNK *var_s1;

    var_s1 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B05D8;
    var_s0 = M2C_FIELD(arg0, M2C_UNK **, 0x114);
    if (var_s0 == NULL) {
        goto block_2;
    }
    func_00275C90(var_s0);
    func_0041A3B0(var_s0);
block_2:
    func_00165220((u8 *)var_s1 + 0xA0);
    M2C_FIELD(var_s1, M2C_UNK **, 0) = &D_006A2E98;
    func_0041A3B0(var_s1);
    return;
}

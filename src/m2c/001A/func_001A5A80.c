#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00275C90();                      /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
extern M2C_UNK D_006A65E8;
extern M2C_UNK D_006AC338;
extern M2C_UNK D_006AC3F8;

void func_001A5A80(void *arg0) {
    void *var_s0;
    void *var_s1;

    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AC338;
    var_s1 = M2C_FIELD(arg0, void **, 0xC);
    if (var_s1 == NULL) {
        goto block_2;
    }
    func_00275C90(var_s1);
    func_0041A3B0(var_s1);
block_2:
    M2C_FIELD(var_s0, M2C_UNK **, 0x38C) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x35C) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x310) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006AC3F8;
    func_0041A3B0(var_s0);
    return;
}

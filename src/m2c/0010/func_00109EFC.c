#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00288530();                     /* extern */
M2C_UNK func_0038BF60();                      /* extern */
M2C_UNK func_0038C030();                      /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A32A8;
extern M2C_UNK D_006A33A8;

void func_00109EFC(void *arg0) {
    void *temp_t5;
    void *var_s0;
    void *var_s1;

    var_s1 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A33A8;
    temp_t5 = M2C_FIELD(arg0, void **, 0x5C);
    M2C_FIELD(var_s1, M2C_UNK **, 0x58) = (M2C_UNK *) ((u8 *)&D_006A33A8 + 0x3C);
    if (temp_t5 == NULL) {
        goto block_3;
    }
    func_0038C030(temp_t5);
    var_s0 = M2C_FIELD(var_s1, void **, 0x5C);
    if (var_s0 == NULL) {
        goto block_3;
    }
    func_0038BF60(var_s0);
    func_0041A3B0(var_s0);
block_3:
    func_00288530(0x13);
    M2C_FIELD(var_s1, M2C_UNK **, 0x58) = &D_006A32A8;
    M2C_FIELD(var_s1, M2C_UNK **, 0) = &D_006A2E98;
    func_0041A3B0(var_s1);
    return;
}

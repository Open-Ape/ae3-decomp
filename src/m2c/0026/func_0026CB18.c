#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00391070();                   /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
extern M2C_UNK *D_006496F4;

void func_0026CB18(void) {
    M2C_UNK **var_s1;
    M2C_UNK *var_s0;

    var_s1 = &D_006496F4;
    var_s0 = D_006496F4;
    if (var_s0 == NULL) {
        goto block_2;
    }
    func_00391070((u8 *)var_s0 + 0x2C);
    func_0041A3B0(var_s0);
block_2:
    D_006496F4 = NULL;
    return;
}

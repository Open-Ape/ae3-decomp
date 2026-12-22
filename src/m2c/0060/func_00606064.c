#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378190();                  /* extern */
M2C_UNK func_00378B88();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_00603860();                  /* extern */
extern M2C_UNK D_006B6540;

void func_00606064(M2C_UNK **arg0) {
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;

    var_s1 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B6540;
    var_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x180);
    if (var_s0 == NULL) {
        goto block_2;
    }
    func_00378B88(var_s0);
    func_0041A3B0(var_s0);
block_2:
    func_00603860((u8 *)var_s1 + 0x90);
    func_00378190(var_s1);
    func_0041A3B0(var_s1);
    return;
}

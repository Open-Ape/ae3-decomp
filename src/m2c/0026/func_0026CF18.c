#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003910B8();                   /* extern */
extern M2C_UNK *D_006496F4;

void func_0026CF18(void) {
    M2C_UNK **var_s0;

    var_s0 = &D_006496F4;
    func_003910B8((u8 *)D_006496F4 + 0x2C);
    *D_006496F4 = (M2C_UNK *)2;
    return;
}

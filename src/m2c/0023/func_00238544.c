#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0026EE54();                   /* extern */
M2C_UNK func_004F27A0();     /* extern */
extern s8 D_0072D3F0;
extern M2C_UNK D_00772580;
extern s32 D_00772584;

void func_00238544(s32 arg0) {
    M2C_UNK *var_s0;

    if (D_0072D3F0 != 0) {
        goto block_2;
    }
    D_00772584 = -1;
    D_0072D3F0 = 1;
block_2:
    var_s0 = &D_00772580;
    var_s0 = &D_00772580;
    func_004F27A0(&D_00772580, 0, arg0);
    var_s0 = (M2C_UNK *)((u8 *)&D_00772580 + 8);
    func_0026EE54(var_s0);
    return;
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0026EF44();                   /* extern */
M2C_UNK func_004F27A0();     /* extern */
extern s8 D_006496F0;
extern s8 D_0072D3F0;
extern M2C_UNK D_00772580;
extern s32 D_00772584;

void func_002385FC(s32 arg0) {
    M2C_UNK *var_s0;

    if (D_0072D3F0 != 0) {
        goto block_2;
    }
    D_00772584 = -1;
    D_0072D3F0 = 1;
block_2:
    var_s0 = &D_00772580;
    var_s0 = &D_00772580;
    func_004F27A0(&D_00772580, 2, arg0);
    var_s0 = (u8 *)&D_00772580 + 8;
    D_006496F0 = 1;
    func_0026EF44(var_s0);
    return;
}

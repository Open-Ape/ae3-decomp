#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                   /* extern */
M2C_UNK func_00508384();                   /* extern */
M2C_UNK func_00508448();        /* extern */
extern M2C_UNK *D_006AF308;
extern M2C_UNK D_006AF328;
extern s8 D_0072D3A0;
typedef struct { void *vt; s32 x; } S72D448;
extern S72D448 D_0072D448;

void func_0024BA0C(M2C_UNK *arg0) {
    M2C_UNK *var_s0;

    *arg0 = &D_006AF308;
    var_s0 = arg0;
    if (D_0072D3A0 != 0) {
        goto block_2;
    }
    D_0072D448.vt = &D_006AF328;
    D_0072D448.x = 0;
    D_0072D3A0 = 1;
block_2:
    func_00508448(&D_0072D448, arg0);
    func_00508384((u8 *)var_s0 + 4);
    func_0041A3B0(var_s0);
    return;
}

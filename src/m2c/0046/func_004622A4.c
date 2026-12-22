#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00111C04();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
void func_004623A0();                     /* static */
extern M2C_UNK D_006A44A8;

void func_004622A4(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006A44A8;
    func_004623A0((u8 *)arg0 + 0x68);
    func_00111C04(var_s0);
    func_0041A3B0(var_s0);
    return;
}

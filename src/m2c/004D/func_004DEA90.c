#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015A6C4();                      /* extern */
M2C_UNK func_00255838();                            /* extern */
M2C_UNK func_0036EE10();                            /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_004DE58C();                      /* extern */
M2C_UNK func_004DE6A4();                      /* extern */
M2C_UNK func_004DE754();                      /* extern */
extern M2C_UNK D_006A5AE8;
extern M2C_UNK D_006ADE30;

void func_004DEA90(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &D_006ADE30;
    var_s0 = arg0;
    func_00255838();
    func_0036EE10();
    func_004DE754((u8 *)var_s0 + 0x14);
    func_004DE6A4((u8 *)var_s0 + 0x10);
    func_004DE58C((u8 *)var_s0 + 0xC);
    func_0015A6C4((u8 *)var_s0 + 8);
    *var_s0 = &D_006A5AE8;
    func_0041A3B0(var_s0);
    return;
}

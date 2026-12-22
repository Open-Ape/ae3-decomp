#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015A6C4();                      /* extern */
M2C_UNK func_00255838();                            /* extern */
M2C_UNK func_0036EE10();                            /* extern */
extern M2C_UNK D_006A5AE8;
extern M2C_UNK D_006AE6E0;

void func_004F17B4(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &D_006AE6E0;
    var_s0 = arg0;
    func_00255838();
    func_0036EE10();
    func_004F12A0((u8 *)var_s0 + 0x14);
    func_004F11F0((u8 *)var_s0 + 0x10);
    func_004F10A4((u8 *)var_s0 + 0xC);
    func_0015A6C4((u8 *)var_s0 + 8);
    *var_s0 = &D_006A5AE8;
    return;
}

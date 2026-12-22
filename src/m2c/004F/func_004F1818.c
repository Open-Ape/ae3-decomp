#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015A6C4();                      /* extern */
M2C_UNK func_00255838();                            /* extern */
M2C_UNK func_0036EE10();                            /* extern */
M2C_UNK func_0041A3B0();                        /* extern */
M2C_UNK func_004F10A4();                      /* extern */
M2C_UNK func_004F11F0();                      /* extern */
M2C_UNK func_004F12A0();                      /* extern */
extern M2C_UNK D_006A5AE8;
extern M2C_UNK D_006AE6E0;

void func_004F1818(u8 *arg0) {
    u8 *var_s0;

    *(void **)arg0 = &D_006AE6E0;
    var_s0 = arg0;
    func_00255838();
    func_0036EE10();
    func_004F12A0(var_s0 + 0x14);
    func_004F11F0(var_s0 + 0x10);
    func_004F10A4(var_s0 + 0xC);
    func_0015A6C4(var_s0 + 8);
    *(void **)var_s0 = &D_006A5AE8;
    func_0041A3B0(var_s0);
    return;
}

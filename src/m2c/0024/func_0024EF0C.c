#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800();              /* extern */
M2C_UNK func_00626FB0();              /* extern */

void func_0024EF0C(M2C_UNK *arg0, s32 arg1, s32 arg2) {
    M2C_UNK *var_s0;
    s32 n;
    s32 off;

    var_s0 = func_0041B800(0x64);
    func_00626FB0((u32) var_s0, arg0);
    M2C_FIELD(var_s0, s32 *, 0x14) = 0;
    M2C_FIELD(var_s0, s32 *, 8) = -1;
    M2C_FIELD(arg0, M2C_UNK **, 0x30) = var_s0;
    n = M2C_FIELD(arg0, s32 *, 0x14);
    M2C_FIELD(var_s0, void **, 4) = NULL;
    M2C_FIELD(var_s0, s32 *, 0x60) = 0;
    M2C_FIELD(var_s0, s32 *, 0x18) = 0;
    if (n == 0) {
        off = M2C_FIELD(arg0, s32 *, 8) + M2C_FIELD(arg0, s32 *, 0xC) * arg2;
    } else {
        off = M2C_FIELD(arg0, s32 *, 8) + n * arg2;
    }
    if (n == 0) {
        n = M2C_FIELD(arg0, s32 *, 0xC);
    }
    func_0024E10C(M2C_FIELD(arg0, M2C_UNK **, 0x30),
                  M2C_FIELD(arg0, s32 *, 0x2C) + M2C_FIELD(arg0, s32 *, 0xC) * arg1, off, n);
    M2C_FIELD(arg0, s32 *, 0x38) = arg1;
}

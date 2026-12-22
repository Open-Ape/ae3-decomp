#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003327B0();           /* extern */
s128 *func_0041B800();                       /* extern */
M2C_UNK func_00441F40(); /* extern */
void func_0033BE88(); /* static */
extern s128 *D_00697220;
extern M2C_UNK D_006B3238;
extern M2C_UNK D_0070F650;

s128 *func_00339CD8(s32 arg0) {
    s128 *var_s0;
    s32 var_s1;
    s128 sp[2];

    var_s1 = arg0;
    var_s0 = func_0041B800(0xE0);
    func_003327B0(sp, &D_0070F650);
    func_0033BE88(var_s0, sp, sp, 1);
    M2C_FIELD(var_s0, s32 *, 0x6C) = var_s1;
    M2C_FIELD(var_s0, s32 *, 0x70) = 0xB;
    M2C_FIELD(var_s0, s8 *, 0x74) = 0;
    M2C_FIELD(var_s0, s8 *, 0x75) = 0;
    M2C_FIELD(var_s0, s8 *, 0x76) = 0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B3238;
    M2C_FIELD(var_s0, s32 *, 0x78) = 0;
    M2C_FIELD(var_s0, s32 *, 0x7C) = 0;
    M2C_FIELD(var_s0, s128 *, 0x90) = (s128) M2C_ERROR(/* unknown instruction: por $t7, $zero, $zero */);
    M2C_FIELD(var_s0, s32 *, 0x80) = 0;
    M2C_FIELD(var_s0, s32 *, 0x84) = 0;
    func_00441F40((u8 *)var_s0 + 0xA0);
    D_00697220 = var_s0;
    return var_s0;
}

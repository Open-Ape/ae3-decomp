#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_0036EDAC(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK); /* extern */
M2C_UNK func_00512334();                /* extern */
M2C_UNK func_005123FC();           /* extern */
M2C_UNK (***func_0051BEFC(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), M2C_UNK (***arg2)(M2C_UNK), M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051BF70(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), s32 arg2, M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051BFE0(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), s32 arg2, M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C050(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), s32 arg2, M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C0B8(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), M2C_UNK (***arg2)(M2C_UNK), M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C144(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), M2C_UNK (***arg2)(M2C_UNK), M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C4FC(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK)))(M2C_UNK); /* static */
extern M2C_UNK (*D_006A4438)(M2C_UNK **);
extern M2C_UNK (*D_006A4470)(M2C_UNK **);
extern M2C_UNK (*D_006A4508)(M2C_UNK **);
extern M2C_UNK (*D_006A4B48)(M2C_UNK **);
extern M2C_UNK (*D_006AF7B8)(M2C_UNK **);
extern M2C_UNK (*D_006AF7F0)(M2C_UNK **);

void func_005129B8(void *arg0, void *arg1, void *arg2, s32 arg3) {
    u8 sp[16];
    s8 sp10;
    void *var_s0;

    sp10 = 0;
    var_s0 = arg0;
    M2C_FIELD(var_s0, s32 *, 0x40) = arg3;
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(var_s0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(var_s0, s128 *, 0x20) = (s128) M2C_FIELD(arg2, s128 *, 0);
    M2C_FIELD(var_s0, s128 *, 0x30) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
    M2C_FIELD(var_s0, s128 *, 0x50) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(var_s0, s128 *, 0x60) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    func_00512334(arg0 + 0x70, &sp10);
    func_005123FC(var_s0 + 0x80, sp);
    M2C_FIELD(var_s0, s16 *, 0x84) = -1;
    M2C_FIELD(var_s0, s32 *, 0x88) = 0;
    M2C_FIELD(var_s0, s16 *, 0x86) = -1;
    M2C_FIELD(var_s0, s8 *, 0x8C) = 0;
}

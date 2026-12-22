#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00252E1C())(M2C_UNK, s128 *, M2C_UNK); /* extern */
M2C_UNK (***func_0036EDAC(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK); /* extern */
M2C_UNK func_0036F150(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK (***func_00510F9C(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK))(M2C_UNK); /* extern */
M2C_UNK (***func_005112BC(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK))(M2C_UNK); /* extern */
M2C_UNK (***func_00511374(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK))(M2C_UNK); /* extern */
M2C_UNK func_00519F94(void *, M2C_UNK);             /* extern */
M2C_UNK func_0051A050(void *, M2C_UNK);             /* extern */
M2C_UNK (***func_0051BEFC(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK))(M2C_UNK); /* extern */
M2C_UNK (***func_0051C050(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), s32, M2C_UNK))(M2C_UNK); /* extern */
M2C_UNK (***func_0051DB6C(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK); /* extern */
extern M2C_UNK (*D_006A4438)(M2C_UNK **);

void func_00519BA8(void *arg0) {
    u8 sp[0x20];
    void *var_s0;
    void *var_s1;

    M2C_FIELD(arg0, s32 *, 0) = 0;
    var_s0 = arg0;
    M2C_FIELD(var_s0, s32 *, 4) = 0;
    M2C_FIELD(var_s0, s32 *, 8) = 0;
    M2C_FIELD(var_s0, s32 *, 0xC) = 0;
    var_s1 = var_s0 + 0xC;
    M2C_FIELD(var_s0, s32 *, 0x10) = 0;
    M2C_FIELD(var_s0, s32 *, 0x14) = 0;
    func_0036F150(arg0 + 0x18, 0xB0, 8, 0);
    M2C_FIELD(var_s0, s8 *, 0x28) = 0;
    func_00519F94(var_s0, 2);
    func_0051A050(var_s1, 8);
}

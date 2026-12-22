#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00252E1C())(M2C_UNK, s8 *, M2C_UNK); /* extern */
M2C_UNK (***func_003704E8(s32))(M2C_UNK, s8 *, M2C_UNK); /* extern */
void func_0052B048();                     /* static */
extern M2C_UNK D_006B0008;
extern M2C_UNK (**D_006EFDD8)(M2C_UNK *, s8 *, M2C_UNK);

void func_0052A978(void *arg0, void *arg1) {
    s128 temp_t7;
    void *var_s0;
    void *var_s1;

    var_s0 = arg0;
    var_s1 = arg1;
    func_0052B048(arg0);
    M2C_FIELD(var_s0, s32 *, 0x140) = 0;
    M2C_FIELD(var_s0, s128 *, 0x1B0) = (s128) M2C_FIELD(var_s1, s128 *, 0);
    M2C_FIELD(var_s0, s32 *, 0x1F0) = 0;
    M2C_FIELD(var_s0, s32 *, 0x1F8) = 0;
    M2C_FIELD(var_s0, s32 *, 4) = 0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B0008;
    M2C_FIELD(var_s0, s32 *, 8) = 0;
    M2C_FIELD(var_s0, s128 *, 0x1C0) = (s128) M2C_FIELD(var_s1, s128 *, 0x10);
    temp_t7 = 0;
    M2C_FIELD(var_s0, s128 *, 0x1E0) = temp_t7;
    M2C_FIELD(var_s0, s128 *, 0x1D0) = temp_t7;
}

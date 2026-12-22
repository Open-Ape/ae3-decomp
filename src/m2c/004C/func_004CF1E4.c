#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF33C(void *);                      /* extern */
M2C_UNK func_0041A3B0(s32);                         /* extern */
M2C_UNK func_0049C148(void *);                      /* extern */
M2C_UNK func_00626C68(s128 **);                     /* extern */
M2C_UNK func_00626C70(s128 **);                     /* extern */
M2C_UNK func_00626D48(void *, s128 **);             /* extern */
extern M2C_UNK D_006AD748;
extern M2C_UNK D_006AD780;

void func_004CF1E4(void *arg0) {
    u8 sp[0x10];
    s128 **var_s1;
    void *var_s0;
    void *var_s2;

    var_s0 = arg0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006AD748;
    var_s1 = var_s0 + 0x28;
    var_s2 = var_s0 + 0x14;
    func_00626D48(M2C_FIELD(arg0, s32 *, 0x28) - 0xC, sp);
    func_00626C70(sp);
    func_00626C68(var_s1);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006AD780;
    func_00626D48(M2C_FIELD(var_s0, s32 *, 0x14) - 0xC, sp);
    func_00626C70(sp);
    func_0049C148(var_s2);
    func_001EF33C(var_s0);
    func_0041A3B0((s32) var_s0);
}

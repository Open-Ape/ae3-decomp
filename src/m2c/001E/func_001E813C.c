#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF33C(void *);                      /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK func_0049C148(s32);                         /* extern */
M2C_UNK func_004CC008(s32);                         /* extern */
M2C_UNK func_00626C70(s128 *);                      /* extern */
M2C_UNK func_00626D48(void *, s128 *);              /* extern */
extern M2C_UNK D_006AD5A8;

void func_001E813C(void *arg0) {
    u8 sp[0x10];
    s32 var_s2;
    void *var_s0;
    void *var_s1;

    var_s1 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AD5A8;
    var_s0 = M2C_FIELD(arg0, void **, 0x14);
    var_s2 = var_s0 + 8;
    if (var_s0 != NULL) {
        func_004CC008(var_s0 + 0x10);
        func_00626D48(M2C_FIELD(var_s0, s32 *, 8) - 0xC, sp);
        func_00626C70(sp);
        func_0049C148(var_s2);
        func_0041A3B0(var_s0);
    }
    func_001EF33C(var_s1);
    func_0041A3B0(var_s1);
}

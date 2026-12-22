#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF33C(void *);                      /* extern */
M2C_UNK func_0049C148(void *);                      /* extern */
M2C_UNK func_00626C70(s128 **);                     /* extern */
M2C_UNK func_00627FC0(void *, s128 **);             /* extern */
extern M2C_UNK D_006AD780;

void func_004CF404(void *arg0) {
    u8 sp[0x10];
    s32 temp_t5;
    void *temp_t6;
    void *var_s0;
    void *var_s1;

    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AD780;
    var_s1 = arg0 + 0x14;
    temp_t6 = M2C_FIELD(arg0, void **, 0x14);
    temp_t5 = M2C_FIELD(temp_t6, s32 *, -4);
    M2C_FIELD(temp_t6, s32 *, -4) = (s32) (temp_t5 - 1);
    if (temp_t5 <= 0) {
        func_00627FC0(temp_t6 - 0xC, sp);
    }
    func_00626C70(sp);
    func_0049C148(var_s1);
    func_001EF33C(var_s0);
}

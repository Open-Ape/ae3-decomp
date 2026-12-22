#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF33C(void *);                      /* extern */
M2C_UNK func_00626C68(void **);                     /* extern */
M2C_UNK func_00626C70(M2C_UNK **);                  /* extern */
M2C_UNK func_00626D48(void *, M2C_UNK **);          /* extern */
extern M2C_UNK D_006B4090;

void func_005B9828(void *arg0) {
    u8 sp[0x10];
    void **var_s1;
    void **var_s2;
    void *var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B4090;
    var_s1 = var_s0 + 0x20;
    var_s2 = var_s0 + 0x1C;
    func_00626D48(M2C_FIELD(arg0, s32 *, 0x20) - 0xC, sp);
    func_00626C70(sp);
    func_00626C68(var_s1);
    func_00626D48(M2C_FIELD(var_s0, s32 *, 0x1C) - 0xC, sp);
    func_00626C70(sp);
    func_00626C68(var_s2);
    func_001EF33C(var_s0);
}

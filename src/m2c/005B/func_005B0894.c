#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B2B4();                      /* extern */
M2C_UNK func_00352944();                      /* extern */
extern M2C_UNK D_006B3BA8;

void func_005B0894(void *arg0, s32 arg1, void *arg2, f32 fparg0) {
    f32 var_f20;
    void *var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, s128 *, 0x30) = (s128) M2C_FIELD(arg2, s128 *, 0);
    var_f20 = fparg0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B3BA8;
    M2C_FIELD(var_s0, s128 *, 0x40) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
    M2C_FIELD(var_s0, s128 *, 0x50) = (s128) M2C_FIELD(arg2, s128 *, 0x20);
    func_0020B2B4(arg0 + 0x60, arg1);
    M2C_FIELD(var_s0, f32 *, 0x68) = var_f20;
    func_00352944(var_s0);
}

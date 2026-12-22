#include "common.h"
#include "m2c_macros.h"

void *func_00256538();                      /* extern */
s32 func_00268AA4();                             /* extern */
M2C_UNK func_00441F40(); /* extern */

void *func_0010F6E8(void *arg0, void *arg1, s32 arg2) {
    s32 var_s2;
    void *temp_v0;
    void *var_s0;
    void *var_s1;

    var_s0 = arg0;
    var_s1 = arg1;
    var_s2 = arg2;
    func_00441F40(var_s0);
    temp_v0 = func_00256538(func_00268AA4(M2C_FIELD(var_s1, s32 *, 0x1C)), var_s2);
    M2C_FIELD(var_s0, s128 *, 0) = (s128) M2C_FIELD(temp_v0, s128 *, 0);
    M2C_FIELD(var_s0, s128 *, 0x10) = (s128) M2C_FIELD(temp_v0, s128 *, 0x10);
    M2C_FIELD(var_s0, s128 *, 0x20) = (s128) M2C_FIELD(temp_v0, s128 *, 0x20);
    M2C_FIELD(var_s0, s128 *, 0x30) = (s128) M2C_FIELD(temp_v0, s128 *, 0x30);
    return var_s0;
}

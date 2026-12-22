#include "common.h"
#include "m2c_macros.h"

s128 *func_002564AC();           /* extern */
void *func_00268AA4();                        /* extern */
s32 func_00275ED4();                 /* extern */

s128 *func_00277D0C(void *arg0, s32 arg1, s128 *arg2) {
    s128 *var_s1;
    s128 *var_t5;
    s32 var_s2;
    void *temp_t6;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = arg2;
    var_s2 = arg1;
    if ((M2C_FIELD(arg0, u8 *, 0x176) != 0) && (var_t5 = (s128 *)1, (func_00275ED4(var_s0, 1) == 0))) {
        temp_t6 = M2C_FIELD(var_s0, void **, 0x1C);
        M2C_FIELD(var_s1, s128 *, 0) = M2C_FIELD(temp_t6, s128 *, 0x50);
        M2C_FIELD(var_s1, s128 *, 0x10) = (s128) M2C_FIELD(temp_t6, s128 *, 0x60);
        M2C_FIELD(var_s1, s128 *, 0x20) = (s128) M2C_FIELD(temp_t6, s128 *, 0x70);
        M2C_FIELD(var_s1, s128 *, 0x30) = (s128) M2C_FIELD(temp_t6, s128 *, 0x80);
    } else {
        var_t5 = func_002564AC(func_00268AA4(M2C_FIELD(var_s0, void **, 0x1C)), var_s2, var_s1);
    }
    return var_t5;
}

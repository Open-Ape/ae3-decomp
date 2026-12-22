#include "common.h"
#include "m2c_macros.h"

void *func_0027240C();                   /* extern */
void *func_00359E74();                    /* extern */
M2C_UNK func_00441F40();                        /* extern */
extern s32 D_00649D60;

void func_003838AC(void *arg0, void *arg1) {
    s8 *var_s1;
    void *temp_v0;
    void *var_s0;
    void *var_s2;

    var_s1 = arg0 + 0x10;
    var_s2 = arg0;
    var_s0 = arg1;
    func_00441F40(var_s1);
    temp_v0 = func_0027240C(D_00649D60, var_s0);
    var_s0 = temp_v0;
    if (temp_v0 != NULL) {
        func_00359E74(var_s1, M2C_FIELD(temp_v0, s128 *, 0x30));
        {
        s128 t = M2C_FIELD(var_s0, s128 *, 0x20);
        M2C_FIELD(var_s2, s8 *, 0) = 1;
        M2C_FIELD(var_s2, s128 *, 0x40) = t;
        }
        M2C_FIELD(var_s2, s128 *, 0x50) = (s128) M2C_FIELD(var_s0, s128 *, 0x40);
    } else {
        M2C_FIELD(var_s2, s8 *, 0) = 0;
    }
}

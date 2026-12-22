#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0031AD24(s32);                         /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */
void *func_0031B13C(void *arg0);                    /* static */

void func_0031AF2C(void *arg0) {
    s32 var_s2;
    void *var_s0;

    var_s0 = arg0;
    var_s2 = 3;
    do {
        var_s2 -= 1;
        func_0031AD24(var_s0 + 0x20);
        var_s0 += 0x50;
    } while (var_s2 != -1);
    M2C_FIELD(arg0, s8 *, 0x150) = 0;
    M2C_FIELD(arg0, s8 *, 0x152) = 0;
    M2C_FIELD(arg0, s8 *, 0x153) = 0;
    func_0031B13C(arg0);
}

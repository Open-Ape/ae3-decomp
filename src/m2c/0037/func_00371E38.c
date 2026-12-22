#include "common.h"
#include "m2c_macros.h"

s32 func_002716BC();                                /* extern */
s32 func_00271764();                                /* extern */
s8 func_003713F8();                      /* extern */
void *func_0041B800(s32);                 /* extern */
void func_005BEF2C(void *, void *);              /* extern */

void *func_00371E38(void *arg0) {
    void *var_s0;
    void *var_s1;

    var_s1 = arg0;
    if (M2C_FIELD(arg0, u8 *, 0x249) == 0) {
        goto block_2;
    }
    M2C_FIELD(var_s1, s8 *, 0x24A) = func_003713F8(func_002716BC(), var_s1 + 0x20);
block_2:
    if (M2C_FIELD(var_s1, u8 *, 0x248) == 0) {
        goto block_4;
    }
    M2C_FIELD(var_s1, s8 *, 0x24A) = func_003713F8(func_00271764(), var_s1 + 0x20);
block_4:
    var_s0 = func_0041B800(0xA80);
    func_005BEF2C(var_s0, var_s1);
    return var_s0;
}

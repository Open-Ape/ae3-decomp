#include "common.h"
#include "m2c_macros.h"

s32 func_0025F0CC();                                /* extern */
s32 func_0025F14C(s32, s128 *);                     /* extern */
M2C_UNK func_0035AB88(s128 *, M2C_UNK *);           /* extern */

void func_0010EF44(void *arg0, s32 arg1) {
    u8 sp[0x20];
    s32 temp_s2;

    temp_s2 = func_0025F0CC();
    func_0035AB88(sp, M2C_FIELD(((arg1 * 0x10) + M2C_FIELD(arg0, s32 *, 0x1D4)), M2C_UNK **, 4));
    func_0025F14C(temp_s2, sp);
}

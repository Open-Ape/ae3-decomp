#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036F150(); /* extern */
M2C_UNK *func_0041B800();                    /* extern */
M2C_UNK func_005B9968(); /* extern */
void func_0036F18C();                      /* static */

void func_0036D008(M2C_UNK **arg0) {
    s32 sp[4];
    M2C_UNK *temp_v0;
    void *temp_s0;

    temp_v0 = func_0041B800(0x210);
    temp_s0 = (u8 *)temp_v0 + 0x200;
    func_0036F150(temp_s0, 0x20, 0x18, 0);
    func_0036F18C(temp_s0);
    sp[0] = 0;
    func_005B9968(temp_v0, temp_s0, sp);
    *arg0 = temp_v0;
}

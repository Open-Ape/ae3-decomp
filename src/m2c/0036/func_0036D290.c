#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_005B9968(); /* extern */
void func_0036F18C();                      /* static */

void func_0036D290(M2C_UNK **arg0) {
    s32 sp0;
    u8 *temp_s0;
    u8 *temp_s1;

    temp_s0 = (u8 *)*arg0;
    temp_s1 = temp_s0 + 0x200;
    func_0036F18C(temp_s1);
    sp0 = 0;
    func_005B9968(temp_s0, temp_s1, &sp0);
}

#include "common.h"
#include "m2c_macros.h"

s32 *func_0041B800();                        /* extern */
M2C_UNK func_0050CB20();               /* extern */

void func_00256290(s32 **arg0, s32 arg1) {
    u8 sp[0x10];
    s32 *temp_v0;

    temp_v0 = func_0041B800(0x10);
    *temp_v0 = arg1;
    func_0050CB20((u8 *)temp_v0 + 4, sp);
    *arg0 = temp_v0;
}

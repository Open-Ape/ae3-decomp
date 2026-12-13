#include "common.h"
#include "m2c_macros.h"

s32 func_0033F5BC(s32);                             /* extern */
M2C_UNK func_005996F4(void *);                      /* extern */
M2C_UNK func_005998A4(f32);                         /* extern */

void func_00599694(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x20);
    func_005998A4(1.0f);
    if (func_0033F5BC(temp_s0) == 0) {
        func_005996F4(arg0);
    }
}

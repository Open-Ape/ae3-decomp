#include "common.h"
#include "m2c_macros.h"

void *func_0029157C();                              /* extern */
M2C_UNK func_002AB7F4(s32);                         /* extern */
M2C_UNK func_002ABC60(s32);                         /* extern */

void func_002AB7B4(s32 arg0) {
    if (M2C_FIELD(func_0029157C(), u8 *, 2) != 0) {
        func_002AB7F4(arg0);
        return;
    }
    func_002ABC60(arg0);
}

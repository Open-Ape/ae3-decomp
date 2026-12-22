#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */
s32 func_0032392C();                                /* extern */

void func_00331758(s32 arg0) {
    u32 temp_v0;

    temp_v0 = func_00323908(arg0, func_0032392C());
    if (temp_v0 == M2C_FIELD(arg0, s32 *, 0x10)) {
        return;
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 0x851) != 0) {
        return;
    }
    func_00331540((void *) arg0, temp_v0);
}

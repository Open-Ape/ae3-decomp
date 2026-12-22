#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00441F40();                         /* extern */

void func_0053937C(void *arg0) {
    s32 i;
    s32 *p;

    func_00441F40((u8 *)arg0 + 0x50);
    i = 6;
    while (--i != -1) {
    }
    p = (s32 *)((u8 *)arg0 + 0x30);
    for (i = 6; i >= 0; i--) {
        *p++ = 0;
    }
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
}

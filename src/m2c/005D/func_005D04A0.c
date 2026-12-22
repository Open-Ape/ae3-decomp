#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003785C8(s32);                         /* extern */
M2C_UNK func_0038A42C(void *);                      /* extern */

void func_005D04A0(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x5C) = (u8) M2C_FIELD(arg0, u8 *, 0x6C);
    func_003785C8(M2C_FIELD(arg0, s32 *, 0x70));
    func_0038A42C(arg0 + 0x100);
}

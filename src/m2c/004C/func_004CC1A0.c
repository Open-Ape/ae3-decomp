#include "common.h"
#include "m2c_macros.h"

s32 func_0044E420(M2C_UNK);                         /* extern */
M2C_UNK func_004CC1FC(void *);                      /* extern */

void func_004CC1A0(void *arg0) {
    u8 sp[0x10];
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 0) = func_0044E420(0x18);
    M2C_FIELD(arg0, s32 *, 4) = 0;
    func_004CC1FC(arg0);
}

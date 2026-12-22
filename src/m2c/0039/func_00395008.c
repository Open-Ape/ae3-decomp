#include "common.h"
#include "m2c_macros.h"

void func_0039FCE4(void *);                      /* extern */

void func_00395008(void *arg0, s32 arg1) {
    u8 v = arg1;
    s32 cur = M2C_FIELD(arg0, u8 *, 0x9B0);
    if ((cur | (v ^ 1)) == 0) {
        func_0039FCE4((u8 *)arg0 + 0xD00);
    }
    M2C_FIELD(arg0, u8 *, 0x9B0) = v;
}

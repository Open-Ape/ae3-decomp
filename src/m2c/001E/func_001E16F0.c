#include "common.h"
#include "m2c_macros.h"

s32 func_0037052C();                             /* extern */
M2C_UNK func_004C6C08();          /* extern */
extern M2C_UNK **D_0063F8EC;

void func_001E16F0(s32 arg0) {
    s32 sp[4];
    sp[0] = arg0;
    if (func_0037052C(arg0) & 0xFF) {
        func_004C6C08((u8 *)D_0063F8EC + 0x18, sp);
    }
}

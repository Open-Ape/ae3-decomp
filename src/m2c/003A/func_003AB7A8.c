#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003BD3F8(s32, s32, void *, f32);       /* extern */
void func_003AC370(u128 *, const u128 *, const u128 *, f32);      /* static */

void func_003AB7A8(s32 arg0, s32 arg1, void *arg2, f32 fparg0) {
    func_003AC370(arg0 + 0x10, arg1 + 0x10, arg2 + 0x10, fparg0);
    func_003BD3F8(arg0, arg1, arg2, fparg0);
    func_003BD3F8(arg0 + 0x20, arg1 + 0x20, arg2 + 0x20, fparg0);
}

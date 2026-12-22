#include "common.h"
#include "m2c_macros.h"

/*
Decompilation failure:
Failed to parse instruction at _chunk_444.s line 197: vsqi.xyzw $vf16, ($vi0++)
*/
M2C_UNK func_003BD6D8(s32, s32, f32);               /* extern */
M2C_UNK func_003BD760(s32, s32, f32);               /* extern */
M2C_UNK func_003BD7E8(f32);                         /* extern */

void func_003BD870(s32 arg0, s32 arg1, void *arg2) {
    func_003BD7E8(M2C_FIELD(arg2, f32 *, 8));
    func_003BD760(arg0, arg0, M2C_FIELD(arg2, f32 *, 4));
    func_003BD6D8(arg0, arg0, M2C_FIELD(arg2, f32 *, 0));
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268(s32);                         /* extern */
s32 func_003704E8(s32);                             /* extern */

void func_002D32A4(void *arg0) {
    func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x108)));
    func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x110)));
    func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x10C)));
}

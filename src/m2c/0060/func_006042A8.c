#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00181A00(void *, s32);                         /* extern */

void func_006042A8(void *arg0, s32 arg1) {
    func_00181A00(M2C_FIELD(arg0, s32 *, 4) + 0x5C, arg1);
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035CFCC();                            /* extern */
M2C_UNK func_004014F8(s32, s32, s32, s32);          /* extern */

void func_0035D570(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_0035CFCC();
    func_004014F8(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0xC), arg1, arg2, arg3);
}

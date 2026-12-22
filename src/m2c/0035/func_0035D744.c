#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035CFCC();                   /* extern */
M2C_UNK func_004014F8();  /* extern */

void func_0035D744(void *arg0, s32 arg1) {
    func_0035CFCC(arg0);
    func_004014F8(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0xC), 0x200, arg1, 0);
}

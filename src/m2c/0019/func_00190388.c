#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017C614();             /* extern */
M2C_UNK func_0018F10C();              /* extern */

void func_00190388(s32 arg0, s32 arg1, void *arg2) {
    if (M2C_FIELD(arg2, s32 *, 0x7B8) == 2) {
        func_0018F10C(arg2 + 0x10);
        return;
    }
    func_0017C614(arg2, 7);
}

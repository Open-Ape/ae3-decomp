#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0027651C(void *, s32);                 /* extern */
s32 func_00276530(void *);                          /* extern */

void func_001A1838(s32 arg0, s32 arg1, void *arg2) {
    s32 var_a1;
    void *temp_s0;

    if (M2C_FIELD(arg2, s32 *, 0x608) != 0) {
        var_a1 = (func_00276530(M2C_FIELD(arg2, void **, 0x30)) ^ 1) & 0xFF;
    } else {
        var_a1 = 1;
    }
    func_0027651C(M2C_FIELD(arg2, void **, 0x30), var_a1);
    if (M2C_FIELD(arg2, s32 *, 0x6E8) == 0) {
        return;
    }
    temp_s0 = M2C_FIELD(arg2, void **, 0x8F8);
    func_0027651C(temp_s0, func_00276530(M2C_FIELD(arg2, void **, 0x30)));
}

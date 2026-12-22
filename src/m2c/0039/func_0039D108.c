#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002767F4();                         /* extern */
s32 func_00276B68(s32, void *, s32, s32, f32); /* extern */
M2C_UNK func_002773D4();       /* extern */
extern u8 D_00699E10[][32];

void func_0039D108(void *arg0, s32 arg1) {
    s32 var_s0;

    var_s0 = M2C_FIELD(arg0, s32 *, 0x8D0);
    if (func_00276B68(var_s0, D_00699E10[arg1], 0, 0, 0.0f) != 0) {
        func_002767F4(var_s0);
    }
    func_002773D4(var_s0, 0, 0);
}

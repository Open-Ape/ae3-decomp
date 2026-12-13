#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002767F4(s32);
s32 func_00276B68(s32, void *, u8, s32, f32);
M2C_UNK func_002773D4(s32, M2C_UNK, s32);

void func_004E4210(s32 arg0, void *arg1, s32 arg2, u8 arg3, f32 fparg0) {
    if (func_00276B68(arg0, arg1, 0, arg2, fparg0) != 0) {
        if (arg3) {
            func_002767F4(arg0);
        }
    }
    func_002773D4(arg0, 0, arg2);
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003FC658();
M2C_UNK func_003FC6F8();
extern s32 (*D_0069C0B8)(s32, s32);
extern s32 (**D_00746DF8)(s32, s32, s32, s32);

void func_003CED18(s32 arg0, s32 arg1) {
    if (arg1 == 0) {
        func_003FC6F8(arg0);
        return;
    }
    func_003FC658(arg0);
}

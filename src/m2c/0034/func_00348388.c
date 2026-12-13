#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003482C0(void *, void *, void *, void *, f32, s32, s32);
extern M2C_UNK D_00711D98;

void func_00348388(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_003482C0(arg0, arg0 + 4, (void *)2, &D_00711D98, 1.0f, arg4, arg5);
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
}

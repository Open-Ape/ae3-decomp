#include "common.h"
#include "m2c_macros.h"

void func_003BD450(void *, void *, void *);
M2C_UNK func_003BD3B0(void *, s32, s32);
s32 func_003C3D80(void *, void *, s32, s32);
M2C_UNK func_003C3E00(void *, s32, void *);

s32 func_003C3E40(s32 arg0, void *arg1, s32 arg2, s32 arg3) {
    u8 workspace[0x20] __attribute__((aligned(16)));

    func_003BD3B0(workspace, arg0, arg3 + 0x30);
    func_003BD450(workspace, arg1, workspace);
    func_003C3E00(workspace + 0x10, arg3, arg1);
    return func_003C3D80(workspace, workspace + 0x10, arg2, arg3);
}

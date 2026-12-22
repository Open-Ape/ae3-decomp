#include "common.h"
#include "m2c_macros.h"

int func_003B7738(void *);
void *func_003BAF78(s32);
void func_003BDC50(void *, void *);
M2C_UNK func_003BDCC0(void *, void *, f32);
M2C_UNK func_003B2D30(s32, void *);

void * func_003B2E28(s32 arg0, void *arg1, f32 fparg0, f32 fparg1) {
    u8 workspace[0x40] __attribute__((aligned(16)));

    func_003BDC50(workspace, func_003BAF78(func_003B7738(arg1)));
    func_003BDCC0(workspace, workspace, fparg0);
    func_003BDCC0(workspace + 0x10, workspace + 0x10, fparg1);
    return func_003B2D30(arg0, workspace);
}

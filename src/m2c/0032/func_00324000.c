#include "common.h"
s32 func_0029157C();
s32 func_00291708(s32, s32, f32);
extern f32 D_00649924;

void func_00324000(void *self, u8 arg1, f32 fparg0)
{
    D_00649924 = fparg0;
    func_00291708(func_0029157C(self), arg1, fparg0);
}

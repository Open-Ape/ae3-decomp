#include "common.h"

void func_0023FBB8(void *, const void *, const void *, f32);

void func_0023FDBC(u8 *self, s32 arg, f32 argf0)
{
    u8 *e = self + *(s32 *)(self + 0x14) * 8;
    func_0023FBB8(self, *(s32 *)(e + 4), arg, argf0);
}

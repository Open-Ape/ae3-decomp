#include "common.h"

void func_0023FBB8(u8 *self, s32 b, s32 arg);

void func_0023FDBC(u8 *self, s32 arg)
{
    u8 *e = self + *(s32 *)(self + 0x14) * 8;
    func_0023FBB8(self, *(s32 *)(e + 4), arg);
}

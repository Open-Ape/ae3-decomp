#include "common.h"

u8 func_001DA138(s32 arg0, u8 *arg1, s8 *arg2);

u8 func_001DA0F0(u8 *self, s8 *arg1)
{
    return func_001DA138((s32)self, self + 0x2A4, arg1);
}

#include "common.h"

extern s32 systemRegisters[32] __asm__("D_0076A6C0");

s32 func_00438910(s32 index, s32 value)
{
    systemRegisters[index] = value;
    return value;
}

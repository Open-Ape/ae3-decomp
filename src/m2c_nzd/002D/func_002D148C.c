/* matching device: -Os -G0 -mno-check-zero-division omits redundant checks for constant divisors. */
#include "common.h"

void func_0038F5D4(void *, s32, f32);

void func_002D148C(void *owner, u8 *base, s32 row, s32 ticks)
{
    s32 total = ticks / 60;
    s32 frames = ticks % 60;
    s32 minutes = total / 60;
    s32 seconds = total % 60;
    u8 *p;
    if (minutes >= 100) {
        minutes = 99;
        frames = 59;
        seconds = 59;
    }
    p = base + row * 0x60;
    func_0038F5D4(owner, *(s32 *)(p + 0x260), (f32)(frames % 10));
    func_0038F5D4(owner, *(s32 *)(p + 0x270), (f32)(frames / 10));
    func_0038F5D4(owner, *(s32 *)(p + 0x280), (f32)(seconds % 10));
    func_0038F5D4(owner, *(s32 *)(p + 0x290), (f32)(seconds / 10));
    func_0038F5D4(owner, *(s32 *)(p + 0x2A0), (f32)(minutes % 10));
    func_0038F5D4(owner, *(s32 *)(p + 0x2B0), (f32)(minutes / 10));
}

#include "common.h"
void func_003A61BC(void *, s32, f32, f32);

void func_003A60C8(u8 *self)
{
    u8 *copy = self;
    f32 threshold = 0.3f;

    f32 ratio = *(f32 *)(self + 0x60) / *(f32 *)(self + 0x64);
    if (ratio < threshold) {
        func_003A61BC(self + 0x754, 1, 0.4f, 0.4f);
    } else if (ratio < 0.5f) {
        func_003A61BC(copy + 0x754, 1, 0.3f, 0.8f);
    } else if (ratio < 0.8f) {
        func_003A61BC(copy + 0x754, 1, 0.2f, 1.5f);
    }
}

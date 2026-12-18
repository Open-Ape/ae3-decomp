/* matching device: -Os -G0 -mno-check-zero-division omits the extra trap after the remainder operation. */
#include "common.h"

extern u8 D_00698E48;
f32 func_0036F548(void *, f32, f32);

void func_00332610(s32 *self)
{
    u8 delay[6][2] = { {200, 100}, {2, 2}, {1, 1}, {2, 3}, {1, 1}, {2, 4} };
    if ((u32)self[1] < 7 && self[2] < 7) {
        if (--self[3] <= 0) {
            self[4] = (self[4] + 1) % 6;
            s32 base = delay[self[4]][0];
            f32 r = func_0036F548(&D_00698E48, 0.0f, 1.0f);
            self[3] = base + (s32)(r * (delay[self[4]][1] + 1));
        }
        self[2] = self[4] + 1;
    }
}

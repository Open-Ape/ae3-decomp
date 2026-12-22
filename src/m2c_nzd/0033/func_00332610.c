/* matching device: -Os -G0 -mno-check-zero-division omits the extra trap after the remainder operation. */
#include "common.h"
/* matching device: this folder has no VU0 registers to allocate; the draws of the Japanese version name theirs. */
#define RANDOM_RANGE_REGISTER "vf1"
#include "random_range.h"

void func_00332610(s32 *self)
{
    u8 delay[6][2] = { {200, 100}, {2, 2}, {1, 1}, {2, 3}, {1, 1}, {2, 4} };
    if ((u32)self[1] < 7 && self[2] < 7) {
        if (--self[3] <= 0) {
            self[4] = (self[4] + 1) % 6;
            s32 base = delay[self[4]][0];
            f32 r = randomUpTo(1.0f);
            self[3] = base + (s32)(r * (delay[self[4]][1] + 1));
        }
        self[2] = self[4] + 1;
    }
}

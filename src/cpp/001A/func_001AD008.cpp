#include "common.h"

/* Dimensions and storage order inferred from the nested loops. */
struct NoiseGrid {
    s32 enabled;
    f32 *values;
    s32 rows;
    s32 columns;
    s32 pad;
    s32 ready;
};

extern "C" {
extern u8 D_00698E48[];
f32 func_0036F548(void *, f32, f32);

void func_001AD008(NoiseGrid *grid)
{
    if (grid->enabled) {
        for (s32 x = 0; x < grid->columns; ++x) {
            f32 base = (f32)x * 0.2f + 0.1f;
            for (s32 y = 0; y < grid->rows; ++y) {
                s32 index = grid->columns * y + x;
                grid->values[index] = base + func_0036F548(D_00698E48, 0.0f, 0.1f);
            }
        }
        grid->ready = 1;
    }
}
}

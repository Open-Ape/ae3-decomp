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
extern u8 gameRandom[];
f32 Random_float(void *, f32, f32);

/* When floor models exist, staggers their fall by 0.2 seconds per column with a small random delay for each tile. */
void enemy_MonkeyRobotFloorGrid_beginFall(NoiseGrid *grid)
{
    if (grid->enabled) {
        for (s32 x = 0; x < grid->columns; ++x) {
            f32 base = (f32)x * 0.2f + 0.1f;
            for (s32 y = 0; y < grid->rows; ++y) {
                s32 index = grid->columns * y + x;
                grid->values[index] = base + Random_float(gameRandom, 0.0f, 0.1f);
            }
        }
        grid->ready = 1;
    }
}
}

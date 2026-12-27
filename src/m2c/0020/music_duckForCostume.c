#include "common.h"
#include "m2c_macros.h"

M2C_UNK music_fadeTo(f32, f32);
extern u8 preference_disable_bgm;
extern void *D_006477E8;

/* Lowers the song of the area to 40 % within a third of a second, as the first step of the change to the song of a
 * costume. */
void music_duckForCostume(void) {
    if (preference_disable_bgm == 0) {
        if (M2C_FIELD(D_006477E8, s32 *, 4) == 1) {
            music_fadeTo(0.4f, 0.33f);
            M2C_FIELD(D_006477E8, s32 *, 4) = 3;
        }
    }
}

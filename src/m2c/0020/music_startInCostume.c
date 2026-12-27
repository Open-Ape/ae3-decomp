#include "common.h"
#include "m2c_macros.h"

M2C_UNK music_duckForCostume();
M2C_UNK music_startCostume();
extern M2C_UNK **D_006477E8;
extern s32 D_0064991C;

/* Changes to the music of the costume at once when a stage or an area begins and the player is already transformed. */
void music_startInCostume(void) {
    if ((M2C_FIELD(D_006477E8, M2C_UNK **, 0) == NULL) && (M2C_FIELD(D_006477E8, s32 *, 4) == 1) && (D_0064991C != 0)) {
        music_loadCostume(D_0064991C);
        music_duckForCostume();
        music_startCostume();
    }
}

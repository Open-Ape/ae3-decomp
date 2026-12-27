#include "common.h"
#include "m2c_macros.h"

s32 snapPlayer_returnTrue();
extern s32 *D_006999F8;

/* Counts the frames since the start of the stage and those in which the player may be held. */
void snapPlayer_updateReady(void) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(D_006999F8, s32 *, 0) + 1;
    M2C_FIELD(D_006999F8, s32 *, 0) = temp_t7;
    if (temp_t7 > 0) {
        if (snapPlayer_returnTrue() != 0) {
            M2C_FIELD(D_006999F8, s32 *, 4) = (s32) (M2C_FIELD(D_006999F8, s32 *, 4) + 1);
        } else {
            M2C_FIELD(D_006999F8, s32 *, 4) = 0;
        }
    }
}

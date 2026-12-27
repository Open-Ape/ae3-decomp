#include "common.h"
#include "m2c_macros.h"

M2C_UNK Model_enableFog(s32, M2C_UNK);

/* Ends a color flash at once and gives the model its normal colors back. */
void boss_ColorFlash_stop(void *arg0) {
    s32 temp_t7;

    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x38);
    if (temp_t7 != 0) {
        Model_enableFog(temp_t7, 0);
    }
}

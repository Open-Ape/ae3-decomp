#include "common.h"
#include "m2c_macros.h"

M2C_UNK sound_setEffectRange(f32);

s32 script_enlarge_se_range(void) {
    sound_setEffectRange(2000.0f);
    return 0;
}

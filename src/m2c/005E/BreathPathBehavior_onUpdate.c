#include "common.h"
#include "m2c_macros.h"

f32 PathMotion_getGivenTime(s32);
M2C_UNK PathMotion_moveToTime(s32, f32);

void BreathPathBehavior_onUpdate(void *arg0) {
    PathMotion_moveToTime(M2C_FIELD(arg0, s32 *, 0x14), PathMotion_getGivenTime(M2C_FIELD(arg0, s32 *, 0x14)));
}

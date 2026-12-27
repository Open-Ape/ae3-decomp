#include "common.h"
#include "m2c_macros.h"

M2C_UNK Timer_advance(void *, f32);
M2C_UNK PathMotion_moveToTime(s32, f32);

void VMove_onUpdate(void *arg0) {
    Timer_advance(arg0 + 0x40, 1.0f);
    PathMotion_moveToTime(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0x14), M2C_FIELD(arg0, f32 *, 0x40));
}

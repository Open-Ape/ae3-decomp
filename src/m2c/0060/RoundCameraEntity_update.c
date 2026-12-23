#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_update(s32);
M2C_UNK Timer_advance(void *, f32);

void RoundCameraEntity_update(void *arg0) {
    Timer_advance(arg0 + 0x1B0, 1.0f);
    EntityStateMachine_update(M2C_FIELD(arg0, s32 *, 0x128));
}

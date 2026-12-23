#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_update(s32);
M2C_UNK Timer_advance(void *, f32);

void State_eaves_onUpdate(void *arg0) {
    Timer_advance(arg0 + 0x44, 1.0f);
    Timer_advance(arg0 + 0x40, 1.0f);
    EntityStateMachine_update(M2C_FIELD(arg0, s32 *, 0x48));
}

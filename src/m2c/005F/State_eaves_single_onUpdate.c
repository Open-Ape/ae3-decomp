#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_update(s32);
M2C_UNK Timer_advance(void *, f32);

void State_eaves_single_onUpdate(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s8 *, 0x4F0) = 1;
    Timer_advance(arg0 + 0x44, 1.0f);
    Timer_advance(arg0 + 0x40, 1.0f);
    EntityStateMachine_update(M2C_FIELD(arg0, s32 *, 0x48));
}

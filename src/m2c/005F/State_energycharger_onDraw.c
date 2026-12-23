#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_draw(s32);

void State_energycharger_onDraw(void *arg0) {
    EntityStateMachine_draw(M2C_FIELD(arg0, s32 *, 0x40));
}

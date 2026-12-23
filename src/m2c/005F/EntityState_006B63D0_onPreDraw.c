#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_preDraw(s32);

void EntityState_006B63D0_onPreDraw(void *arg0) {
    EntityStateMachine_preDraw(M2C_FIELD(arg0, s32 *, 0x40));
}

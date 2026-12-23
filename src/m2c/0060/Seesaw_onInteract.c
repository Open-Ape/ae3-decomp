#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_interact(s32);

void Seesaw_onInteract(void *arg0) {
    EntityStateMachine_interact(M2C_FIELD(arg0, s32 *, 0x180));
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_update(s32);

void DemoLauncherEntity_update(void *arg0) {
    EntityStateMachine_update(M2C_FIELD(arg0, s32 *, 0x434));
}

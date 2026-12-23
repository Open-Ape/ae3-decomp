#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_update(s32);
M2C_UNK func_005DC0E8();

void ForceEntity_update(void *arg0) {
    func_005DC0E8(arg0);
    EntityStateMachine_update(M2C_FIELD(arg0, s32 *, 0x108));
}

#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_draw(s32);

void ObjspawnEntity_draw(void *arg0) {
    EntityStateMachine_draw(M2C_FIELD(arg0, s32 *, 0x1F0));
}
